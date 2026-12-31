#!/usr/bin/env python3
"""Writes src/level_adjustment_data.c (LEVEL_ADJUSTMENT.md's move check) from pret's disassemblies.

Usage: gen_learnsets.py <pret dir> [out.c]

<pret dir> holds checkouts of pret/pokered, pret/pokeyellow, pret/pokegold and pret/pokecrystal (any recent
master). For every species #001-#251 the table gives:

- the lowest level at which each move is learnt by level-up, over Red/Blue, Yellow, Gold/Silver and Crystal and over
  the species' pre-evolutions (a move a pre-evolution learns at Lv. N can be known from Lv. N on),
- the moves it can know at any level: a TM/HM (Gen I or Gen II), a Crystal move tutor move or a Gen II egg move of
  its evolution family,
- Lv. 5 for a level-up move a Gen II egg can hatch with because both parents know it.

A species/move pair missing from both tables is a move the species can't get in these games (an event move).

Moves are the games' own move ids (Gen II numbers the 165 Gen I moves the same way). Only text of the disassemblies
is read; no game data is copied from a ROM.
"""
import os
import re
import sys

NUM_SPECIES = 251
NUM_MOVES = 251


def read(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def strip_comment(line):
    return line.split(";", 1)[0].strip()


def parse_consts(path, first_only=True):
    """const_def blocks -> {name: value}. With first_only, stops at the second const_def."""
    out = {}
    value = None
    blocks = 0
    for raw in read(path).splitlines():
        line = strip_comment(raw)
        m = re.match(r"const_def\s*(\S*)", line)
        if m:
            blocks += 1
            if first_only and blocks > 1:
                break
            value = int(m.group(1).replace("$", "0x"), 0) if m.group(1) else 0
            continue
        if value is None:
            continue
        m = re.match(r"const_skip\s*(\S*)", line)
        if m:
            value += int(m.group(1)) if m.group(1) else 1
            continue
        m = re.match(r"const\s+(\w+)", line)
        if m:
            out[m.group(1)] = value
            value += 1
    return out


def parse_labels(text):
    """label -> list of stripped lines until the next label."""
    out = {}
    cur = None
    for raw in text.splitlines():
        m = re.match(r"^(\w+):+", raw)
        if m:
            cur = m.group(1)
            out[cur] = []
            continue
        if cur is not None:
            line = strip_comment(raw)
            if line:
                out[cur].append(line)
    return out


def pointer_table(text, name):
    lines = text.split(name, 1)[1].splitlines()
    out = []
    for raw in lines[1:]:
        line = strip_comment(raw)
        if line.startswith("table_width") or not line:
            continue
        m = re.match(r"dw\s+(\w+)", line)
        if not m:
            break
        out.append(m.group(1))
    return out


def parse_evos_moves(lines, moves, species_ids):
    """Evolution + learnset block -> ([evolved species], [(level, move)])."""
    evos, learn = [], []
    i = 0
    while i < len(lines):  # evolutions until "db 0"
        args = [a.strip() for a in lines[i][2:].split(",")] if lines[i].startswith("db") else []
        i += 1
        if args == ["0"]:
            break
        if args:
            target = args[-1]
            if target in species_ids:
                evos.append(species_ids[target])
    while i < len(lines):
        if not lines[i].startswith("db"):
            i += 1
            continue
        args = [a.strip() for a in lines[i][2:].split(",")]
        i += 1
        if args == ["0"]:
            break
        if len(args) == 2 and args[1] in moves:
            learn.append((int(args[0]), moves[args[1]]))
    return evos, learn


def tmhm_moves(base_text, moves):
    m = re.search(r"tmhm\s+((?:[^\n]*\\\n)*[^\n]*)", base_text)
    if not m:
        return set()
    names = re.split(r"[\s,\\]+", m.group(1).split(";")[0])
    return {moves[n] for n in names if n in moves}


def main():
    pret = sys.argv[1]
    out_path = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(__file__), "../../src/level_adjustment_data.c")
    lowest = [dict() for _ in range(NUM_SPECIES + 1)]  # species -> {move: lowest level-up level}
    any_level = [set() for _ in range(NUM_SPECIES + 1)]
    egg = [set() for _ in range(NUM_SPECIES + 1)]
    evolves_to = [set() for _ in range(NUM_SPECIES + 1)]
    gen2_levelup = [set() for _ in range(NUM_SPECIES + 1)]  # what Gold/Silver/Crystal teach by level-up
    gender = {}      # species -> GENDER_* (Crystal)
    egg_groups = {}  # species -> {EGG_*}

    def learn(species, level, move):
        if level < 1:
            level = 1
        if move not in lowest[species] or level < lowest[species][move]:
            lowest[species][move] = level

    # Gen I: Red/Blue and Yellow
    for game in ("pokered", "pokeyellow"):
        root = os.path.join(pret, game)
        moves = parse_consts(os.path.join(root, "constants/move_constants.asm"))
        internal = parse_consts(os.path.join(root, "constants/pokemon_constants.asm"))
        dex = {k[4:]: v for k, v in parse_consts(os.path.join(root, "constants/pokedex_constants.asm")).items()
               if k.startswith("DEX_")}
        by_internal = {v: k for k, v in internal.items()}
        text = read(os.path.join(root, "data/pokemon/evos_moves.asm"))
        labels = parse_labels(text)
        for i, label in enumerate(pointer_table(text, "EvosMovesPointerTable:")):
            name = by_internal.get(i + 1)
            if name not in dex:
                continue
            evos, ls = parse_evos_moves(labels[label], moves, dex)
            for e in evos:
                evolves_to[dex[name]].add(e)
            for level, move in ls:
                learn(dex[name], level, move)
        bdir = os.path.join(root, "data/pokemon/base_stats")
        for fn in os.listdir(bdir):
            bt = read(os.path.join(bdir, fn))
            m = re.search(r"db\s+DEX_(\w+)", bt)
            if not m or m.group(1) not in dex:
                continue
            sp = dex[m.group(1)]
            m1 = re.search(r"db\s+([\w, ]+?)\s*;\s*level 1 learnset", bt)
            for n in (m1.group(1).split(",") if m1 else []):
                n = n.strip()
                if n in moves and moves[n] != 0:
                    learn(sp, 1, moves[n])
            any_level[sp] |= tmhm_moves(bt, moves)

    # Gen II: Gold/Silver and Crystal (dex order)
    for game in ("pokegold", "pokecrystal"):
        root = os.path.join(pret, game)
        moves = parse_consts(os.path.join(root, "constants/move_constants.asm"))
        species = parse_consts(os.path.join(root, "constants/pokemon_constants.asm"))
        species = {k: v for k, v in species.items() if 1 <= v <= NUM_SPECIES}
        text = read(os.path.join(root, "data/pokemon/evos_attacks.asm"))
        labels = parse_labels(text)
        ptrs = pointer_table(read(os.path.join(root, "data/pokemon/evos_attacks_pointers.asm")), "EvosAttacksPointers::")
        for i, label in enumerate(ptrs[:NUM_SPECIES]):
            evos, ls = parse_evos_moves(labels[label], moves, species)
            for e in evos:
                evolves_to[i + 1].add(e)
            for level, move in ls:
                learn(i + 1, level, move)
                gen2_levelup[i + 1].add(move)
        etext = read(os.path.join(root, "data/pokemon/egg_moves.asm"))
        elabels = parse_labels(etext)
        eptrs = pointer_table(read(os.path.join(root, "data/pokemon/egg_move_pointers.asm")), "EggMovePointers::")
        for i, label in enumerate(eptrs[:NUM_SPECIES]):
            for line in elabels.get(label, []):
                n = line[2:].strip() if line.startswith("db") else ""
                if n in moves:
                    egg[i + 1].add(moves[n])
        bdir = os.path.join(root, "data/pokemon/base_stats")
        for fn in os.listdir(bdir):
            bt = read(os.path.join(bdir, fn))
            m = re.search(r"^\s*db\s+(\w+)\s*;\s*(\d+)", bt, re.M)
            if not m or m.group(1) not in species:
                continue
            any_level[species[m.group(1)]] |= tmhm_moves(bt, moves)
            g = re.search(r"db\s+(GENDER_\w+)", bt)
            e = re.search(r"dn\s+(EGG_\w+)\s*,\s*(EGG_\w+)", bt)
            if g and e:
                gender[species[m.group(1)]] = g.group(1)
                egg_groups[species[m.group(1)]] = {e.group(1), e.group(2)}

    # pre-evolutions: what a pre-evolution learns or knows at any level, the evolved form can know too
    pre = [set() for _ in range(NUM_SPECIES + 1)]
    for s in range(1, NUM_SPECIES + 1):
        for e in evolves_to[s]:
            pre[e].add(s)

    def ancestors(s, seen=None):
        seen = set() if seen is None else seen
        for p in pre[s]:
            if p not in seen:
                seen.add(p)
                ancestors(p, seen)
        return seen

    def combine():
        fl = [dict() for _ in range(NUM_SPECIES + 1)]
        fa = [set() for _ in range(NUM_SPECIES + 1)]
        for s in range(1, NUM_SPECIES + 1):
            for a in [s] + sorted(ancestors(s)):
                for mv, lv in lowest[a].items():
                    if mv not in fl[s] or lv < fl[s][mv]:
                        fl[s][mv] = lv
                fa[s] |= any_level[a] | egg[a]
        return fl, fa

    # Gen II breeding: an egg hatches knowing a move the baby learns by level-up when both parents know it. The
    # mother is of the baby's family (female possible, not in the No Eggs group), the father a male of a species
    # sharing an egg group with her (Ditto passes nothing). The baby hatches at Lv. 5, so the move is known from 5 on.
    # Repeated until nothing changes (chain breeding: a bred move makes more fathers).
    descendants = [set() for _ in range(NUM_SPECIES + 1)]
    for s in range(1, NUM_SPECIES + 1):
        for a in ancestors(s):
            descendants[a].add(s)
    roots = [s for s in range(1, NUM_SPECIES + 1) if not pre[s]]
    female = lambda s: gender.get(s) not in ("GENDER_F0", "GENDER_UNKNOWN", None)
    male = lambda s: gender.get(s) not in ("GENDER_F100", "GENDER_UNKNOWN", None)
    breeds = lambda s: bool(egg_groups.get(s, set()) - {"EGG_NONE", "EGG_DITTO"})
    while True:
        fl, fa = combine()
        knows = [set(fl[s]) | fa[s] for s in range(NUM_SPECIES + 1)]
        added = False
        for r in roots:
            mothers = [s for s in [r] + sorted(descendants[r]) if female(s) and breeds(s)]
            groups = set().union(*(egg_groups[s] for s in mothers)) - {"EGG_NONE", "EGG_DITTO"} if mothers else set()
            fathers = [s for s in range(1, NUM_SPECIES + 1) if male(s) and egg_groups.get(s, set()) & groups]
            for mv in sorted(gen2_levelup[r]):
                if lowest[r].get(mv, 99) <= 5:
                    continue
                if any(mv in knows[m] for m in mothers) and any(mv in knows[f] for f in fathers):
                    lowest[r][mv] = 5
                    added = True
        if not added:
            break
    final_lowest, final_any = fl, fa
    for s in range(1, NUM_SPECIES + 1):
        # a move it also gets at any level never limits the level
        for mv in list(final_lowest[s]):
            if mv in final_any[s]:
                del final_lowest[s][mv]

    # minimum obtainable levels: the spec's table ("3 (2 JP B)": 3, and 2 with Japanese Blue's trades)
    spec = read(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../docs/specs/LEVEL_ADJUSTMENT.md"))
    min_level = {}
    for m in re.finditer(r"^\|\s*(\d{3})\s*\|[^|]*\|\s*([^|]*?)\s*\|", spec, re.M):
        cell = m.group(2)
        nums = re.match(r"(\d+)\*?(?:\s*\((\d+)\s*JP B\))?$", cell)
        if not nums:
            sys.exit("unreadable minimum level %r for #%s" % (cell, m.group(1)))
        main_lv = int(nums.group(1))
        min_level[int(m.group(1))] = (main_lv, int(nums.group(2)) if nums.group(2) else main_lv)
    if sorted(min_level) != list(range(1, NUM_SPECIES + 1)):
        sys.exit("the spec's table does not list #001-#251 once each")

    # names: Crystal's constants (dex order, move ids), as C enumerators in include/hippodrome/pokemon_ids.h
    fixes = {"MR__MIME": "MR_MIME", "FARFETCH_D": "FARFETCHD", "PSYCHIC_M": "PSYCHIC"}
    croot = os.path.join(pret, "pokecrystal")
    sp_names = {v: fixes.get(k, k) for k, v in parse_consts(os.path.join(croot, "constants/pokemon_constants.asm")).items()
                if 1 <= v <= NUM_SPECIES}
    mv_names = {v: fixes.get(k, k) for k, v in parse_consts(os.path.join(croot, "constants/move_constants.asm")).items()
                if 1 <= v <= NUM_MOVES}
    assert len(sp_names) == NUM_SPECIES and len(mv_names) == NUM_MOVES
    S = lambda s_: "HU_SPECIES_" + sp_names[s_]
    M = lambda m: "HU_MOVE_" + mv_names[m]
    special = {"NIDORAN_F": "Nidoran♀", "NIDORAN_M": "Nidoran♂", "FARFETCHD": "Farfetch'd", "MR_MIME": "Mr. Mime",
               "HO_OH": "Ho-Oh"}
    pretty = lambda s_: special.get(sp_names[s_], sp_names[s_].title())

    out_dir = os.path.dirname(os.path.abspath(out_path))
    ids_path = os.path.normpath(os.path.join(out_dir, "../include/hippodrome/pokemon_ids.h"))
    with open(ids_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("/* Gen I / II species (national dex) and move ids, named after pret's disassemblies. Generated by\n")
        f.write(" * tools/level_adjustment/gen_learnsets.py; do not edit by hand. */\n")
        f.write("#ifndef HIPPODROME_POKEMON_IDS_H\n#define HIPPODROME_POKEMON_IDS_H\n\n")
        f.write("typedef enum hu_species {\n    HU_SPECIES_NONE = 0,\n")
        for s_ in range(1, NUM_SPECIES + 1):
            f.write("    %s = %d,\n" % (S(s_), s_))
        f.write("    HU_SPECIES_COUNT = %d\n} hu_species;\n\n" % NUM_SPECIES)
        f.write("typedef enum hu_move {\n    HU_MOVE_NONE = 0,\n")
        for m in range(1, NUM_MOVES + 1):
            f.write("    %s = %d,\n" % (M(m), m))
        f.write("    HU_MOVE_COUNT = %d\n} hu_move;\n\n#endif\n" % NUM_MOVES)

    entries = 0
    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("// Generated by tools/level_adjustment/gen_learnsets.py from pret's pokered, pokeyellow, pokegold and\n")
        f.write("// pokecrystal disassemblies. Do not edit by hand.\n")
        f.write("//\n")
        f.write("// Per species: learns = { move, lowest level it can legally know it at } (level-up in any of RB/Y/GS/C,\n")
        f.write("// its pre-evolutions included; 5 for a move a Gen II egg hatches with because both parents know it),\n")
        f.write("// sorted by level; any = moves it can know at any level (TM/HM, Crystal tutor, Gen II egg move of its\n")
        f.write("// family). A move in neither list is one it never gets in these games.\n")
        f.write("#include \"level_adjustment_data.h\"\n\n")
        for s_ in range(1, NUM_SPECIES + 1):
            name = sp_names[s_].lower()
            ls = sorted(final_lowest[s_].items(), key=lambda kv: (kv[1], kv[0]))
            entries += len(ls)
            f.write("// #%03d %s\n" % (s_, pretty(s_)))
            f.write("static const hu_la_learn learns_%s[] = {\n" % name)
            for mv, lv in ls:
                f.write("    { %s, %d },\n" % (M(mv), lv))
            f.write("    { HU_MOVE_NONE, 0 },\n};\n")
            f.write("static const unsigned char any_%s[] = {\n" % name)
            for mv in sorted(m for m in final_any[s_] if m <= NUM_MOVES):
                f.write("    %s,\n" % M(mv))
            f.write("    HU_MOVE_NONE,\n};\n\n")
        f.write("const hu_la_species_data hu_la_species[HU_LA_NUM_SPECIES] = {\n")
        f.write("    // minimum obtainable level (docs/specs/LEVEL_ADJUSTMENT.md), the same with Japanese Blue's trades\n")
        for s_ in range(1, NUM_SPECIES + 1):
            name = sp_names[s_].lower()
            f.write("    [%s - 1] = { %d, %d, learns_%s, any_%s },\n" % (S(s_), min_level[s_][0], min_level[s_][1], name, name))
        f.write("};\n")
    print("wrote %s and %s: %d level-up entries" % (out_path, ids_path, entries))

if __name__ == "__main__":
    main()
