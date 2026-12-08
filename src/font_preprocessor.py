from PIL import Image
import argparse


def convert_bdf_to_png(input_file, output_file):

    with open(input_file, "r") as f:
        lines = f.readlines()

    glyphs = {}
    font_width = 0
    font_height = 0

    encoding = None
    bitmap = []
    in_bitmap = False

    for line in lines:

        line = line.strip()

        if line.startswith("FONTBOUNDINGBOX"):
            parts = line.split()
            font_width = int(parts[1])
            font_height = int(parts[2])

        elif line.startswith("STARTCHAR"):
            encoding = None
            bitmap = []
            in_bitmap = False

        elif line.startswith("ENCODING"):
            encoding = int(line.split()[1])

        elif line == "BITMAP":
            in_bitmap = True

        elif line == "ENDCHAR":

            if encoding is not None and 0 <= encoding < 128:
                glyphs[encoding] = bitmap.copy()

            in_bitmap = False

        elif in_bitmap:
            bitmap.append(line)

    # Validate dimensions
    if font_width <= 0 or font_height <= 0:
        raise ValueError("Invalid BDF font bounding box")

    # Create transparent RGBA image
    image_width = 128 * font_width
    image_height = font_height

    image = Image.new(
        "RGBA",
        (image_width, image_height),
        (0, 0, 0, 0)
    )

    pixels = image.load()

    # Render all 128 ASCII characters
    for code in range(128):

        if code not in glyphs:
            continue

        glyph = glyphs[code]

        for y, row in enumerate(glyph):

            value = int(row, 16)

            for x in range(font_width):

                bit = (value >> (len(row) * 4 - 1 - x)) & 1

                if bit:
                    pixels[code * font_width + x, y] = (
                        0, 0, 0, 255
                    )

    # Save transparent PNG
    image.save(output_file, "PNG")

    print("Conversion successful")
    print("Characters: 0-127")
    print("Image size:", image.size)
    print("Color mode: RGBA")
    print("Background: Transparent")


if __name__ == "__main__":

    parser = argparse.ArgumentParser()

    parser.add_argument("input")
    parser.add_argument("output")

    args = parser.parse_args()

    convert_bdf_to_png(args.input, args.output)
