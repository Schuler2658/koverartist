#!/usr/bin/env python3

import re
import subprocess
import sys
from pathlib import Path
from xml.sax.saxutils import escape


def fail(message: str) -> None:
    print(f"FEHLER: {message}", file=sys.stderr)
    sys.exit(1)


def run_lsdvd(device: str) -> str:
    try:
        result = subprocess.run(
            ["lsdvd", device],
            text=True,
            capture_output=True,
            check=True,
        )
    except FileNotFoundError:
        fail("lsdvd ist nicht installiert.")
    except subprocess.CalledProcessError as exc:
        fail(exc.stderr.strip() or "lsdvd konnte die DVD nicht auslesen.")

    return result.stdout


def parse_lsdvd(text: str) -> tuple[str, list[str]]:
    disc_title = "DVD"

    match = re.search(r"^Disc Title:\s*(.+)$", text, re.MULTILINE)
    if match:
        disc_title = match.group(1).strip()

    title_lines = re.findall(
        r"^Title:\s*(\d+), Length:\s*([0-9:.]+)\s+"
        r"Chapters:\s*(\d+), Cells:\s*(\d+), "
        r"Audio streams:\s*(\d+), Subpictures:\s*(\d+)",
        text,
        re.MULTILINE,
    )

    if not title_lines:
        fail("Keine DVD-Titel gefunden.")

    # Der längste Titel wird als Haupttitel verwendet.
    def duration_seconds(value: str) -> float:
        h, m, s = value.split(":")
        return int(h) * 3600 + int(m) * 60 + float(s)

    longest = max(
        title_lines,
        key=lambda item: duration_seconds(item[1]),
    )

    number, length, chapters, cells, audio, subs = longest

    entry = (
        f"DVD Titel {int(number):02d} | "
        f"Laufzeit {length} | "
        f"{chapters} Kapitel | "
        f"Audio {audio} | "
        f"Untertitel {subs}"
    )

    return disc_title, [entry]


def write_koad(output: Path, title: str, entries: list[str]) -> None:
    lines = [
        '<?xml version="1.0" encoding="UTF-8" ?>',
        '<KoverArtistDisc creator="KoverArtist" version="0.7.6">',
        "  <Disc>",
        f"    <Title>{escape(title)}</Title>",
    ]

    for entry in entries:
        lines.append(f"    <Entry>{escape(entry)}</Entry>")

    lines += [
        "  </Disc>",
        "</KoverArtistDisc>",
        "",
    ]

    output.write_text("\n".join(lines), encoding="utf-8")


def main() -> None:
    if len(sys.argv) != 3:
        print(
            f"Verwendung: {Path(sys.argv[0]).name} /dev/sr0 AUSGABE.koad",
            file=sys.stderr,
        )
        sys.exit(2)

    device = sys.argv[1]
    output = Path(sys.argv[2])

    text = run_lsdvd(device)
    title, entries = parse_lsdvd(text)
    write_koad(output, title, entries)

    print(f"Disc: {title}")
    print(f"Ausgabe: {output}")
    print(f"Eintrag: {entries[0]}")


if __name__ == "__main__":
    main()
