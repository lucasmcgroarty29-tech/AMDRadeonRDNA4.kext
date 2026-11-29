#!/usr/bin/env python3
"""Create a review-safe copy of an OpenCore config.plist.

Only SMBIOS identity fields under PlatformInfo are changed. The source file
is never modified. Requires Python 3.9+ and the standard library only.
"""
from __future__ import annotations

import argparse
import os
import plistlib
import sys
from pathlib import Path
from typing import Any

GENERIC_REDACT = {
    "systemserialnumber": "REDACTED-SERIAL",
    "mlb": "REDACTED-MLB",
    "systemuuid": "REDACTED-UUID",
    "rom": None,
}
SMBIOS_REDACT = {
    "boardserialnumber": "REDACTED-BOARD-SERIAL",
    "chassisserialnumber": "REDACTED-CHASSIS-SERIAL",
}


def redact(value: Any, prefix: str = "", parents: tuple[str, ...] = ()) -> tuple[Any, list[str]]:
    """Return a recursively copied plist with only PlatformInfo identity fields redacted."""
    changed: list[str] = []
    if isinstance(value, dict):
        result = {}
        for key, item in value.items():
            key_name = str(key)
            key_lower = key_name.lower()
            path = f"{prefix}.{key_name}" if prefix else key_name
            replacement = None
            is_identity = False

            if parents[-2:] == ("platforminfo", "generic") and key_lower in GENERIC_REDACT:
                replacement = GENERIC_REDACT[key_lower]
                is_identity = True
            elif parents[-2:] == ("platforminfo", "smbios") and key_lower in SMBIOS_REDACT:
                replacement = SMBIOS_REDACT[key_lower]
                is_identity = True

            if is_identity:
                if key_lower == "rom":
                    # OpenCore stores ROM as six bytes. Preserve its plist type and length.
                    result[key] = bytes(len(item)) if isinstance(item, (bytes, bytearray)) else "REDACTED-ROM"
                else:
                    result[key] = replacement
                changed.append(path)
            else:
                result[key], nested = redact(item, path, parents + (key_lower,))
                changed.extend(nested)
        return result, changed

    if isinstance(value, list):
        result = []
        for index, item in enumerate(value):
            child, nested = redact(item, f"{prefix}[{index}]", parents)
            result.append(child)
            changed.extend(nested)
        return result, changed

    return value, changed


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Write a redacted copy of an OpenCore config.plist for review."
    )
    parser.add_argument("config", type=Path, help="path to a copied EFI/OC/config.plist")
    parser.add_argument("-o", "--output", type=Path, help="output path (default: config.redacted.plist)")
    parser.add_argument("--force", action="store_true", help="replace an existing output file")
    args = parser.parse_args()

    source = args.config.expanduser().resolve()
    output = (args.output.expanduser().resolve() if args.output else
              source.with_name(source.stem + ".redacted" + source.suffix))

    if not source.is_file():
        parser.error(f"source file does not exist: {source}")
    if source == output:
        parser.error("output must be a different file; the original is never overwritten")
    if output.exists():
        try:
            if os.path.samefile(source, output):
                parser.error("output refers to the source file (including via a hard link); refusing to overwrite it")
        except OSError as exc:
            parser.error(f"could not verify that source and output are different files: {exc}")
        if not args.force:
            parser.error(f"output already exists (use --force to replace it): {output}")

    try:
        with source.open("rb") as stream:
            original = plistlib.load(stream)
    except (OSError, plistlib.InvalidFileException, ValueError) as exc:
        print(f"error: could not read plist: {exc}", file=sys.stderr)
        return 2

    if not isinstance(original, dict):
        print("error: expected the OpenCore plist root to be a dictionary", file=sys.stderr)
        return 2

    cleaned, changed = redact(original)
    if not changed:
        print("warning: no recognised PlatformInfo SMBIOS identity keys were found", file=sys.stderr)

    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open("wb") as stream:
        plistlib.dump(cleaned, stream, fmt=plistlib.FMT_XML, sort_keys=False)

    print(f"Redacted copy written: {output}")
    print(f"Identity fields replaced: {len(changed)}")
    for path in changed:
        print(f"  {path}")
    print("The source config was not changed. Review the output before sharing it.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
