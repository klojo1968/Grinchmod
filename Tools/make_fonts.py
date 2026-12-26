#!/usr/bin/env python3
"""Pre-render TrueType fonts into the files the Enemy Territory renderer loads.

Writes fonts/<name>_<size>.dat plus its texture pages and packs them into a pk3.

  pip install pillow
  python make_fonts.py --ariblk C:/Windows/Fonts/ariblk.ttf \\
                       --courbd C:/Windows/Fonts/courbd.ttf \\
                       --hd-only --pk3 zz_fonts_hd.pk3
  python make_fonts.py --ariblk My-Bold.ttf --courbd My-Mono.ttf \\
                       --set mine --pk3 zz_fonts_mine.pk3

--set NAME   files are picked up with  ui_fontSet NAME  (up to 8 letters/digits)
--hd-only    only the 2x sizes, keeping the stock fonts on small screens
"""
import argparse
import re
import struct
import sys
import zipfile

from PIL import Image, ImageDraw, ImageFont

SIZES = {"ariblk": (16, 27), "courbd": (21, 30)}
GLYPHS = 256
DAT_SIZE = GLYPHS * 80 + 4 + 64     # sizeof(fontInfo_t)
GAP = 2                             # stops neighbours bleeding when filtered


def char_for(code):
    if code < 32 or code == 127:
        return None
    try:
        return bytes([code]).decode("cp1252")
    except UnicodeDecodeError:
        return None


def tga(page):
    """32-bit uncompressed TGA, white with the coverage in alpha, bottom-up."""
    w, h = page.size
    white = Image.new("L", page.size, 255)
    rgba = Image.merge("RGBA", (white, white, white, page))
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, w, h, 32, 8)
    return header + rgba.transpose(Image.FLIP_TOP_BOTTOM).tobytes()     # RGB are all 255


def render(ttf, name, size):
    """Return {path: bytes} for one font at one point size."""
    font = ImageFont.truetype(ttf, size)
    dim = 256 if size <= 30 else 512
    pages = [Image.new("L", (dim, dim), 0)]
    x = y = row = 0
    records = []

    for code in range(GLYPHS):
        ch = char_for(code)
        left = top = right = bottom = advance = 0
        if ch:
            left, top, right, bottom = font.getbbox(ch, anchor="ls")    # from the baseline
            advance = round(font.getlength(ch))
        w, h = max(0, right - left), max(0, bottom - top)

        if x + w + GAP > dim:
            x, y, row = 0, y + row + GAP, 0
        if y + h + GAP > dim:
            pages.append(Image.new("L", (dim, dim), 0))
            x = y = row = 0

        if w and h:
            ImageDraw.Draw(pages[-1]).text((x - left, y - top), ch, font=font, fill=255, anchor="ls")

        shader = f"fonts/{name}_{size}_{len(pages) - 1}.tga".encode("ascii")
        if len(shader) > 31:
            sys.exit(f"name too long for the engine: {shader.decode()}")

        # height, top, bottom, pitch (the engine uses it as the left offset),
        # xSkip, imageWidth, imageHeight, s, t, s2, t2, handle, shaderName
        records.append(struct.pack(
            "<7i4fi32s", h, -top, -bottom, left, advance, w, h,
            x / dim, y / dim, (x + w) / dim, (y + h) / dim, 0, shader))

        if w:
            x += w + GAP
            row = max(row, h)

    dat_name = f"fonts/{name}_{size}.dat"
    dat = b"".join(records) + struct.pack("<f64s", 48.0 / size, dat_name.encode("ascii"))
    assert len(dat) == DAT_SIZE

    files = {dat_name: dat}
    for i, page in enumerate(pages):
        files[f"fonts/{name}_{size}_{i}.tga"] = tga(page)
    return files


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--ariblk", required=True, help="TTF for the two heavy UI fonts")
    ap.add_argument("--courbd", required=True, help="TTF for the two fixed-width UI fonts")
    ap.add_argument("--set", default="", help="font set name for ui_fontSet")
    ap.add_argument("--hd-only", action="store_true", help="skip the 1x sizes")
    ap.add_argument("--pk3", required=True, help="output pk3")
    args = ap.parse_args()

    if args.set and not re.fullmatch(r"[A-Za-z0-9]{1,8}", args.set):
        ap.error("--set takes 1 to 8 letters or digits")

    files = {}
    for face, sizes in SIZES.items():
        name = f"{args.set}_{face}" if args.set else face
        for size in sizes:
            for scale in ((2,) if args.hd_only else (1, 2)):
                files.update(render(getattr(args, face), name, size * scale))

    with zipfile.ZipFile(args.pk3, "w", zipfile.ZIP_DEFLATED) as z:
        for path, data in files.items():
            z.writestr(path, data)
    print(f"{args.pk3}: {len(files)} files")


if __name__ == "__main__":
    main()
