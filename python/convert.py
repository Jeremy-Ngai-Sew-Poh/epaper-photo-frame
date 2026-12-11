from pathlib import Path
from PIL import Image, ImageOps

DEFAULT_6COLOR_PALETTE = {
    0x0F: (0, 0, 0),        # TFT_BLACK
    0x00: (255, 255, 255),  # TFT_WHITE
    0x0D: (30, 90, 200),    # TFT_BLUE
    0x0B: (240, 210, 20),   # TFT_YELLOW
    0x02: (35, 150, 75),    # TFT_GREEN
    0x06: (210, 35, 35),    # TFT_RED
}


def _dither_6color(
    img: Image.Image,
    palette_map: dict[int, tuple[int, int, int]],
    dither: bool,
) -> list[int]:
    w, h = img.size
    pixels = list(img.getdata())
    err = [[0.0, 0.0, 0.0] for _ in range(w * h)]
    codes = list(palette_map.keys())
    rgbs = list(palette_map.values())
    out_codes = []

    for y in range(h):
        for x in range(w):
            idx = y * w + x
            r = pixels[idx][0] + (err[idx][0] if dither else 0.0)
            g = pixels[idx][1] + (err[idx][1] if dither else 0.0)
            b = pixels[idx][2] + (err[idx][2] if dither else 0.0)

            best_i = 0
            best_dist = float("inf")
            for i, (pr, pg, pb) in enumerate(rgbs):
                dist = (r - pr) ** 2 + (g - pg) ** 2 + (b - pb) ** 2
                if dist < best_dist:
                    best_dist = dist
                    best_i = i

            chosen_code = codes[best_i]
            out_codes.append(chosen_code)

            if dither:
                pr, pg, pb = rgbs[best_i]
                er, eg, eb = r - pr, g - pg, b - pb
                if x + 1 < w:
                    err[idx + 1][0] += er * 7 / 16
                    err[idx + 1][1] += eg * 7 / 16
                    err[idx + 1][2] += eb * 7 / 16
                if y + 1 < h:
                    if x > 0:
                        err[idx + w - 1][0] += er * 3 / 16
                        err[idx + w - 1][1] += eg * 3 / 16
                        err[idx + w - 1][2] += eb * 3 / 16
                    err[idx + w][0] += er * 5 / 16
                    err[idx + w][1] += eg * 5 / 16
                    err[idx + w][2] += eb * 5 / 16
                    if x + 1 < w:
                        err[idx + w + 1][0] += er * 1 / 16
                        err[idx + w + 1][1] += eg * 1 / 16
                        err[idx + w + 1][2] += eb * 1 / 16

    return out_codes


def make_6color_bin(
    input_path: str | Path,
    output_bin: str | Path,
    width: int,
    height: int,
    dither: bool = True,
    preview_path: str | Path | None = "preview.png",
    palette_map: dict[int, tuple[int, int, int]] = DEFAULT_6COLOR_PALETTE,
    centering: tuple[float, float] = (0.5, 0.5),
):
    img = Image.open(input_path)
    img = ImageOps.exif_transpose(img).convert("RGB")
    img = ImageOps.fit(img, (width, height), method=Image.Resampling.LANCZOS, centering=centering)

    px_codes = _dither_6color(img, palette_map, dither)

    packed = bytearray()
    for i in range(0, len(px_codes), 2):
        hi = px_codes[i] & 0x0F
        lo = px_codes[i + 1] & 0x0F if (i + 1) < len(px_codes) else 0x0
        packed.append((hi << 4) | lo)

    if preview_path:
        prev_rgb = [palette_map[c] for c in px_codes]
        prev_img = Image.new("RGB", (width, height))
        prev_img.putdata(prev_rgb)
        prev_img.save(preview_path)

    output_bin = Path(output_bin)
    output_bin.parent.mkdir(parents=True, exist_ok=True)
    with open(output_bin, "wb") as f:
        f.write(packed)

    expected_len = (width * height + 1) // 2
    actual_len = output_bin.stat().st_size
    print(f"Saved {output_bin} ({actual_len} bytes, expected {expected_len} bytes)")
    if preview_path:
        print(f"Saved color preview to {preview_path}")


def batch_make_6color_bin(
    input_dir: str | Path,
    output_dir: str | Path,
    width: int,
    height: int,
    prefix: str = "photo_",
    pad: int = 2,
    start_index: int = 1,
    dither: bool = True,
    save_previews: bool = True,
    preview_dir: str | Path | None = None,
    extensions: set[str] | None = None,
    palette_map: dict[int, tuple[int, int, int]] = DEFAULT_6COLOR_PALETTE,
    centering: tuple[float, float] = (0.5, 0.5),
):
    in_path = Path(input_dir)
    out_path = Path(output_dir)
    out_path.mkdir(parents=True, exist_ok=True)

    prev_path = Path(preview_dir) if preview_dir else out_path
    if save_previews:
        prev_path.mkdir(parents=True, exist_ok=True)

    valid_exts = extensions or {".jpg", ".jpeg", ".png", ".webp", ".bmp", ".tif", ".tiff"}
    files = sorted(
        f for f in in_path.iterdir()
        if f.is_file() and f.suffix.lower() in valid_exts
    )

    if not files:
        print(f"No matching images found in {in_path}")
        return

    for offset, file_path in enumerate(files):
        num = start_index + offset
        base_name = f"{prefix}{num:0{pad}d}"
        bin_file = out_path / f"{base_name}.bin"
        png_file = (prev_path / f"{base_name}.png") if save_previews else None

        make_6color_bin(
            input_path=file_path,
            output_bin=bin_file,
            width=width,
            height=height,
            dither=dither,
            preview_path=png_file,
            palette_map=palette_map,
            centering=centering,
        )


if __name__ == "__main__":
    batch_make_6color_bin(
        input_dir="input_photos",
        output_dir="output_bin",
        width=800,
        height=480,
        prefix="photo_",
        pad=2,
        dither=True,
        save_previews=True, 
        preview_dir="output_previews",
        centering=(0.5, 0.5),
    )