import os
import sys

try:
    from PIL import Image, ImageDraw, ImageFont
except ImportError:
    print("Ошибка: не установлена библиотека Pillow. Выполните: pip install pillow")
    sys.exit(1)

ASCII_CHARS = [chr(i) for i in range(32, 127)]
CYR_UPPER   = list("АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ")
CYR_LOWER   = list("абвгдежзийклмнопрстуфхцчшщъыьэюя")
ALL_CHARS   = ASCII_CHARS + CYR_UPPER + CYR_LOWER

def find_system_font():
    candidates = [
        "C:/Windows/Fonts/arialbd.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
        "arial.ttf"
    ]
    for path in candidates:
        if os.path.exists(path):
            return path
    return None

def generate_font_c(ttf_path, font_size, char_height, font_name, out_file):
    font = ImageFont.truetype(ttf_path, font_size)
    guard = f"_VARIABLE_FONT_{font_name.upper()}_H"

    out = []
    out.append(f"#ifndef {guard}")
    out.append(f"#define {guard}")
    out.append("/* ")
    out.append(f"**  Font data for {font_name}")
    out.append("*/")
    out.append("")
    out.append('#include "stdint.h"')
    out.append('#include "fontInfo.h"')
    out.append(f"/* Character bitmaps for {font_name} */")
    out.append(f"const uint8_t {font_name}Bitmaps[] = ")
    out.append("{")

    descriptors = []
    offset = 0

    for ch in ALL_CHARS:
        if ch == ' ':
            w = max(3, char_height // 3)
            img = Image.new("1", (w, char_height), 0)
        else:
            bbox = font.getbbox(ch)
            w = max(1, bbox[2] - bbox[0])
            img = Image.new("1", (w, char_height), 0)
            draw = ImageDraw.Draw(img)
            y_pos = max(0, (char_height - font_size) // 2 - bbox[1] + 1)
            draw.text((-bbox[0], y_pos), ch, font=font, fill=1)

        bytes_per_row = (w + 7) // 8
        descriptors.append((w, char_height, offset, ch))
        out.append(f"\t/* @{offset} '{ch}' ({w} pixels wide) */")

        for y in range(char_height):
            row_bytes = []
            visual = ""
            for b in range(bytes_per_row):
                val = 0
                for bit in range(8):
                    x = b * 8 + bit
                    if x < w and img.getpixel((x, y)):
                        val |= (1 << (7 - bit))
                        visual += "#"
                    else:
                        visual += " "
                row_bytes.append(f"0x{val:02X}")
            out.append(f"\t{', '.join(row_bytes)}, // {visual}")

        out.append("")
        offset += char_height * bytes_per_row

    out.append("};")
    out.append("")
    out.append(f"/* Character descriptors for {font_name} */")
    out.append(f"/* {{ [Char width in bits], [Char height in bits], [Offset into {font_name}Bitmaps in bytes] }} */")
    out.append(f"const FONT_CHAR_INFO {font_name}Descriptors[] = ")
    out.append("{")
    for w, h, off, ch in descriptors:
        out.append(f"\t{{{w}, {h}, {off}}}, \t\t/* {ch} */ ")
    out.append("};")
    out.append("")
    out.append(f"/* Font information for {font_name} */")
    out.append(f"const FONT_INFO {font_name}FontInfo =")
    out.append("{")
    out.append(f"\t{char_height}, /*  Character height */")
    out.append("\t' ', /*  Start character */")
    out.append("\t255, /*  End character */")
    out.append("\t1,")
    out.append(f"\t(FONT_CHAR_INFO *){font_name}Descriptors, /*  Character descriptor array */")
    out.append(f"\t(uint8_t *){font_name}Bitmaps, /*  Character bitmap array */")
    out.append("};")
    out.append("")
    out.append("#endif")

    with open(out_file, "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")
    print(f"OK: {out_file}")

def generate_font_info_h(font_names, out_file="fontInfo.h"):
    out = [
        "#ifndef _FONT_INFO_H",
        "#define _FONT_INFO_H",
        "",
        "////////////////////////////////////////////////////////////////////////////////",
        "typedef struct _font_char_info",
        "{",
        "  uint8_t CharWidth;",
        "  uint8_t CharHeight;",
        "  uint16_t Offset;",
        "}FONT_CHAR_INFO;",
        "",
        "////////////////////////////////////////////////////////////////////////////////",
        "typedef struct _font_info",
        "{",
        "  uint8_t CharacterHeight;//Высота символа",
        "  uint16_t StartCharacter;//Начальный символ в массиве",
        "  uint16_t EndCharacter;//Конечный символ в сассиве",
        "  uint8_t spase;//Длина пробела между символами",
        "  FONT_CHAR_INFO *Descriptors;//разместить ао FLASH?? Указатель на описание параметров буквы",
        "  uint8_t *Bitmaps;//разместить ао FLASH?? Указатель собственно на массив с буквой",
        "}FONT_INFO;",
        ""
    ]
    for name in font_names:
        out.append(f"extern const FONT_INFO {name}FontInfo;")
    out.append("#endif")

    with open(out_file, "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")
    print(f"OK: {out_file}")

if __name__ == "__main__":
    ttf_path = find_system_font()
    if not ttf_path:
        print("Ошибка: не найден системный .ttf шрифт.")
        sys.exit(1)

    fonts = [
        (14, 18, "uiFont_14pt"),
        (16, 20, "uiFont_16pt"),
        (26, 30, "uiFont_26pt"),
    ]

    for f_size, c_height, name in fonts:
        generate_font_c(ttf_path, f_size, c_height, name, f"{name}.c")
    generate_font_info_h([name for _, _, name in fonts])
