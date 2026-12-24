#!/usr/bin/env python3

import argparse
import re
from pathlib import Path

from PIL import Image, ImageOps, ImageSequence


SIZE = 8


def c_identifier(name):
    name = re.sub(r"\W", "_", name)
    if not name or name[0].isdigit():
        name = "_" + name
    return name


def brightness_to_pwm(pixel, gamma=2.2):
    normalized = pixel / 255.0
    corrected = normalized ** gamma
    return round(corrected * 15)


def prepare_frame(frame, fit_mode="contain"):
    # Composite transparency against black.
    frame = frame.convert("RGBA")

    background = Image.new("RGBA", frame.size, (0, 0, 0, 255))
    frame = Image.alpha_composite(background, frame).convert("L")

    if fit_mode == "contain":
        frame.thumbnail((SIZE, SIZE), Image.Resampling.LANCZOS)

        result = Image.new("L", (SIZE, SIZE), 0)
        x = (SIZE - frame.width) // 2
        y = (SIZE - frame.height) // 2
        result.paste(frame, (x, y))

    elif fit_mode == "cover":
        result = ImageOps.fit(
            frame,
            (SIZE, SIZE),
            method=Image.Resampling.LANCZOS
        )

    else:
        result = frame.resize(
            (SIZE, SIZE),
            Image.Resampling.LANCZOS
        )

    return result


def pack_frame(image, gamma=2.2):
    # 8 rows x 4 bytes.
    # Even columns = upper nibble.
    # Odd columns  = lower nibble.

    packed = []

    for y in range(SIZE):
        row = []

        for x in range(0, SIZE, 2):
            p0 = brightness_to_pwm(image.getpixel((x, y)), gamma)
            p1 = brightness_to_pwm(image.getpixel((x + 1, y)), gamma)

            row.append((p0 << 4) | p1)

        packed.append(row)

    return packed


def load_animation(path, fit_mode, gamma):
    frames = []

    with Image.open(path) as image:
        for frame in ImageSequence.Iterator(image):
            converted = prepare_frame(frame.copy(), fit_mode)

            duration = frame.info.get(
                "duration",
                image.info.get("duration", 100)
            )

            duration = max(1, int(duration or 100))

            packed = pack_frame(converted, gamma)

            # Merge consecutive identical frames.
            if frames and frames[-1][0] == packed:
                frames[-1][1] += duration
            else:
                frames.append([packed, duration])

    return frames


def generate_c(frames, name):
    output = []

    output.append(f"static const animationFrame {name}Frames[] = {{")

    for frame, duration in frames:
        output.append("    {.frame = {")

        for row in frame:
            values = ", ".join(f"0x{value:02X}" for value in row)
            output.append(f"        {{{values}}},")

        output.append(f"    }}, .durationms = {duration}}},")

    output.append("};")
    output.append("")

    output.append(f"static const animation {name} = {{")
    output.append(f"    .frames = {name}Frames,")
    output.append(
        f"    .frame_count = sizeof({name}Frames) / "
        f"sizeof({name}Frames[0])"
    )
    output.append("};")
    output.append("")

    return "\n".join(output)


def main():
    parser = argparse.ArgumentParser(
        description="Convert animations into STM32 8x8 matrix frames."
    )

    parser.add_argument("input", type=Path)
    parser.add_argument(
        "-o",
        "--output-dir",
        type=Path,
        default=Path("."),
        help="Output directory for generated .h file (default: current directory)",
    )
    parser.add_argument(
        "-n",
        "--name",
        default=None,
        help="C identifier / output stem (default: input filename)",
    )

    parser.add_argument(
        "--fit",
        choices=["contain", "cover", "stretch"],
        default="contain"
    )

    parser.add_argument(
        "--gamma",
        type=float,
        default=2.2,
        help="Brightness gamma correction (default: 2.2)"
    )

    args = parser.parse_args()

    if args.gamma <= 0:
        raise SystemExit("Gamma must be greater than zero.")

    raw_name = args.name if args.name is not None else args.input.stem
    name = c_identifier(raw_name)

    frames = load_animation(args.input, args.fit, args.gamma)

    if not frames:
        raise SystemExit("No frames found.")

    code = (
        "#pragma once\n"
        '#include "animation.h"\n\n'
        + generate_c(frames, name)
    )

    args.output_dir.mkdir(parents=True, exist_ok=True)
    output_path = args.output_dir / f"{name}.h"
    output_path.write_text(code)

    total_duration = sum(duration for _, duration in frames)

    print(f"Frames: {len(frames)}")
    print(f"Duration: {total_duration} ms")
    print(f"Gamma: {args.gamma}")
    print(f"Output: {output_path}")


if __name__ == "__main__":
    main()
