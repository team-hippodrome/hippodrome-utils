#!/usr/bin/env python3
"""Writes assets/font/unifont_subset.hex: the GNU Unifont glyphs of every character the ports' translation tables and
their own screens use, in Unifont's .hex format (CODEPOINT:HEXBITS, 16 rows of 8 or 16 pixels), and
assets/font/unifont_subset.otf: the same characters as an outline font, for text drawn by Dear ImGui (launchers).

The .hex file also has the Chinese characters of GB 2312 (simplified) and Big5's first level (common traditional ones),
because players can bring Pokemon with Chinese nicknames from newer games. No table has them, so the outline font, which
only draws the ports' own texts, leaves them out.

The ports draw translated text with these glyphs (hippodrome/text_font.h). Kana and the Han characters
of Japanese (those Shift JIS has) come from unifont_jp (Japanese glyph shapes), everything else from unifont. The set is the union of every port's tables, so run
it with all of them after any table gains characters (a port's checkout of each repository):
    python3 tools/font/make_unifont_subset.py --tables ../plethron/translations/*.csv ../stadion/translation/*.csv \
        ../diaulos/translation/*.csv
    (--extra <file>: strings a port draws itself that are in no table; --fonts: where unifont*.otf are)
--check only reports characters missing from the committed subset (exit 1 when any are).

Unifont is dual licensed under the GNU GPL 2+ with the GNU font embedding exception and the SIL Open Font License 1.1
(assets/font/LICENSE-unifont.txt). No ROM data goes into these files.
"""
import argparse
import csv
import os
import sys

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "assets", "font", "unifont_subset.hex")
OUT_OTF = os.path.join(ROOT, "assets", "font", "unifont_subset.otf")
# Columns that hold no text to draw (the rest are languages: ja/jp, en, es, de, pt, ko, fr, it, kanji ...).
KEY_COLUMNS = {"id", "md5", "addr", "address", "kana", "note"}
# Text Plethron draws itself, besides its tables: the language select screen (text_lookup.cpp kNames and prompt).
EXTRA = "にほんご 日本語 English Español Deutsch Português 한국어 Français Italiano Press C◀ for AI translations ?"


def add_table_args(ap):
    ap.add_argument("--tables", nargs="*", default=[], help="translation tables (CSV) of every port")
    ap.add_argument("--extra", nargs="*", default=[], help="UTF-8 text files of strings a port draws itself")


def wanted_chars(tables=(), extra=()):
    chars = set(chr(c) for c in range(0x20, 0x7F))
    chars.update(chr(c) for c in range(0xA0, 0x100))  # Latin-1: accents for es/de/pt
    chars.update(EXTRA)
    for path in extra:
        with open(path, encoding="utf-8") as f:
            chars.update(f.read())
    for path in tables:
        with open(path, newline="", encoding="utf-8") as f:
            for row in csv.DictReader(f):
                for col, cell in row.items():
                    if col is not None and col not in KEY_COLUMNS:
                        chars.update(cell or "")
    return sorted(c for c in chars if c not in "\n\r\t")


def is_han(cp):
    return 0x4E00 <= cp < 0xA000 or 0x3400 <= cp < 0x4DC0


def is_japanese(cp):
    if is_han(cp):
        try:
            chr(cp).encode("cp932")
        except UnicodeEncodeError:
            return False
        return True
    return 0x3000 <= cp < 0x3100 or 0xFF00 <= cp < 0xFFF0


def chinese_chars():
    """The Han characters of GB 2312 and of Big5's first level."""
    high = range(0xA1, 0xFF)
    chars = set()
    for encoding, leads, trails in (("gb2312", range(0xB0, 0xF8), high), ("big5", range(0xA4, 0xC7), (*range(0x40, 0x7F), *high))):
        for lead in leads:
            for trail in trails:
                chars.update(bytes([lead, trail]).decode(encoding, "ignore"))
    return {c for c in chars if is_han(ord(c))}


def render(font, ch):
    width = int(round(font.getlength(ch)))
    if width not in (8, 16):
        return None
    img = Image.new("1", (width, 16), 0)
    draw = ImageDraw.Draw(img)
    draw.fontmode = "1"
    draw.text((0, 14), ch, font=font, fill=1, anchor="ls")  # Unifont's baseline is row 14
    if not ch.isspace() and img.getbbox() is None:
        return None
    rows = []
    for y in range(16):
        bits = 0
        for x in range(width):
            bits = (bits << 1) | (1 if img.getpixel((x, y)) else 0)
        rows.append(f"{bits:0{width // 4}X}")
    return "".join(rows)


def read_hex(path):
    glyphs = {}
    if os.path.exists(path):
        for line in open(path, encoding="ascii"):
            line = line.strip()
            if line and not line.startswith("#"):
                cp, bits = line.split(":")
                glyphs[int(cp, 16)] = bits
    return glyphs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--fonts", default="/usr/share/fonts/opentype/unifont")
    ap.add_argument("--check", action="store_true")
    add_table_args(ap)
    args = ap.parse_args()
    if not args.tables:
        ap.error("--tables: give every port's translation tables (the subset is shared)")
    chars = wanted_chars(args.tables, args.extra)
    if args.check:
        have = read_hex(OUT)
        missing = [c for c in chars if ord(c) not in have]
        print("missing:", "".join(missing) if missing else "none")
        return 1 if missing else 0
    # The subset only grows: a glyph another port's tables need stays even when this run was not given them.
    from fontTools import subset, ttLib
    drawn = set(chars) | {chr(cp) for cp in ttLib.TTFont(OUT_OTF).getBestCmap()}  # the outline font's
    chars = sorted(drawn | {chr(cp) for cp in read_hex(OUT)} | chinese_chars())
    base = ImageFont.truetype(os.path.join(args.fonts, "unifont.otf"), 16)
    jp = ImageFont.truetype(os.path.join(args.fonts, "unifont_jp.otf"), 16)
    out, missing = [], []
    for ch in chars:
        cp = ord(ch)
        bits = (render(jp, ch) if is_japanese(cp) else None) or render(base, ch)
        if bits is None:
            missing.append(ch)
            continue
        out.append(f"{cp:04X}:{bits}")
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w", encoding="ascii", newline="\n") as f:
        f.write("# GNU Unifont 15.1 subset (GPL-2.0+ with font embedding exception, or OFL-1.1): see LICENSE-unifont.txt\n")
        f.write("# Generated by tools/font/make_unifont_subset.py from the ports' tables; do not edit by hand.\n")
        f.write("\n".join(out) + "\n")
    # the outline version (Japanese shapes for Han and kana, like the bitmaps): Dear ImGui cannot read .hex
    opts = subset.Options()
    opts.name_IDs = ["*"]  # keep the copyright and licence names
    opts.notdef_outline = True
    font = subset.load_font(os.path.join(args.fonts, "unifont_jp.otf"), opts)
    sub = subset.Subsetter(opts)
    sub.populate(unicodes=[ord(c) for c in drawn if c not in missing])
    sub.subset(font)
    subset.save_font(font, OUT_OTF, opts)
    print(f"{len(out)} glyphs -> {os.path.relpath(OUT, ROOT)}, {os.path.relpath(OUT_OTF, ROOT)}" + (f"; no glyph for {''.join(missing)!r}" if missing else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
