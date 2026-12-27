"""Stabilize two independent selector groups in the generated linker script."""
from pathlib import Path
import sys

path = Path(sys.argv[1])
lines = path.read_text().splitlines(keepends=True)
original = lines.copy()


def order_group(archive, objects, sections):
    prefix = f"    *{archive}:"
    expected = sorted(f"{prefix}{obj}.*( {sections})\n" for obj in objects.split())
    indices = [i for i, line in enumerate(lines) if line.startswith(prefix)]
    block = lines[indices[0]:indices[-1]+1] if indices else []
    if sorted(block) != expected:
        sys.exit(f"Seletores divergentes em {archive}. Revise o linker.")
    lines[indices[0]:indices[-1]+1] = expected


order_group("libfreertos.a",
            "event_groups freertos_hooks impure list queue stream_buffer tasks timers",
            ".bss  .bss.*  COMMON")
order_group("libgcc.a", "unwind-dw2 unwind-dw2-fde",
            ".literal  .literal.*  .text  .text.*")
if original != lines:
    path.write_text("".join(lines))
