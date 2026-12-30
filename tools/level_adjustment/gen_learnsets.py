#!/usr/bin/env python3
"""Writes src/level_adjustment_data.c (LEVEL_ADJUSTMENT.md's move check) from pret's disassemblies.

Usage: gen_learnsets.py <pret dir> [out.c]

<pret dir> holds checkouts of pret/pokered, pret/pokeyellow, pret/pokegold and pret/pokecrystal (any recent
master). For every species #001-#251 the table gives:

- the lowest level at which each move is learnt by level-up, over Red/Blue, Yellow, Gold/Silver and Crystal and over
  the species' pre-evolutions (a move a pre-evolution learns at Lv. N can be known from Lv. N on),
- the moves it can know at any level: a TM/HM (Gen I or Gen II), a Crystal move tutor move or a Gen II egg move of
  its evolution family.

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

    final_lowest = [dict() for _ in range(NUM_SPECIES + 1)]
    final_any = [set() for _ in range(NUM_SPECIES + 1)]
    for s in range(1, NUM_SPECIES + 1):
        line = [s] + sorted(ancestors(s))
        for a in line:
            for mv, lv in lowest[a].items():
                if mv not in final_lowest[s] or lv < final_lowest[s][mv]:
                    final_lowest[s][mv] = lv
            final_any[s] |= any_level[a] | egg[a]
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

    entries = []
    offsets = [0]
    for s in range(1, NUM_SPECIES + 1):
        for mv in sorted(final_lowest[s]):
            entries.append((mv, final_lowest[s][mv]))
        offsets.append(len(entries))

    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("// Generated by tools/level_adjustment/gen_learnsets.py from pret's pokered, pokeyellow, pokegold and\n")
        f.write("// pokecrystal disassemblies. Do not edit by hand.\n")
        f.write("#include \"level_adjustment_data.h\"\n\n")
        f.write("// Moves each species can know at any level (TM/HM, Crystal tutor, Gen II egg move of its family),\n")
        f.write("// one bit per move id (bit m & 7 of byte m >> 3).\n")
        f.write("const unsigned char hu_la_any_level[HU_LA_NUM_SPECIES][HU_LA_MOVE_BYTES] = {\n")
        for s in range(1, NUM_SPECIES + 1):
            bits = [0] * ((NUM_MOVES + 8) // 8)
            for mv in final_any[s]:
                if mv <= NUM_MOVES:
                    bits[mv >> 3] |= 1 << (mv & 7)
            f.write("    { " + ", ".join("0x%02X" % b for b in bits) + " }, // %03d\n" % s)
        f.write("};\n\n")
        f.write("// The lowest level-up level of every other move the species (or a pre-evolution) learns by level-up.\n")
        f.write("const hu_la_learn hu_la_learns[%d] = {\n" % len(entries))
        for i in range(0, len(entries), 8):
            f.write("    " + " ".join("{ %d, %d }," % e for e in entries[i:i + 8]) + "\n")
        f.write("};\n\n")
        f.write("// hu_la_learns[hu_la_learn_offsets[s - 1] .. hu_la_learn_offsets[s]) are species s's, sorted by move.\n")
        f.write("const unsigned short hu_la_learn_offsets[HU_LA_NUM_SPECIES + 1] = {\n")
        for i in range(0, len(offsets), 12):
            f.write("    " + " ".join("%d," % o for o in offsets[i:i + 12]) + "\n")
        f.write("};\n\n")
        f.write("// Minimum obtainable level (docs/specs/LEVEL_ADJUSTMENT.md's table), then the same with Japanese Blue's trades.\n")
        f.write("const unsigned char hu_la_min_levels[HU_LA_NUM_SPECIES][2] = {\n")
        for s_ in range(1, NUM_SPECIES + 1):
            f.write("    { %d, %d }, // %03d\n" % (min_level[s_][0], min_level[s_][1], s_))
        f.write("};\n")
    print("wrote %s: %d level-up entries" % (out_path, len(entries)))


if __name__ == "__main__":
    main()
