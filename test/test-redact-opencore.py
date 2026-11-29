#!/usr/bin/env python3
"""Regression tests for the OpenCore SMBIOS identity redactor."""
from __future__ import annotations

import os
import plistlib
import subprocess
import sys
import tempfile
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
REDACTOR = ROOT / "tools" / "rig" / "redact-opencore.py"


def run(*args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(REDACTOR), *args],
        check=False,
        capture_output=True,
        text=True,
    )


def main() -> None:
    sample = {
        "PlatformInfo": {
            "Generic": {
                "SystemSerialNumber": "REAL-SERIAL",
                "MLB": "REAL-MLB",
                "SystemUUID": "11111111-2222-3333-4444-555555555555",
                "ROM": bytes.fromhex("001122334455"),
                "SystemProductName": "MacPro7,1",
            },
            "SMBIOS": {
                "BoardSerialNumber": "REAL-BOARD-SERIAL",
                "ChassisSerialNumber": "REAL-CHASSIS-SERIAL",
                "BIOSVendor": "Apple",
            },
        },
        "DeviceProperties": {
            "Add": {
                "PciRoot(0x0)/Pci(0x1,0x0)": {
                    "ROM": bytes.fromhex("aabbccddeeff"),
                    "SystemSerialNumber": "NON-IDENTITY-PROPERTY",
                    "MLB": "NON-IDENTITY-MLB",
                    "SystemUUID": "NON-IDENTITY-UUID",
                    "BoardSerialNumber": "NON-IDENTITY-BOARD",
                    "ChassisSerialNumber": "NON-IDENTITY-CHASSIS",
                    "AAPL,slot-name": "Slot-1",
                }
            }
        },
        "Kernel": {"Patch": [{"Comment": "keep this patch", "Enabled": True}]},
    }

    with tempfile.TemporaryDirectory() as temp:
        directory = Path(temp)
        source = directory / "config.plist"
        output = directory / "config.redacted.plist"
        source.write_bytes(plistlib.dumps(sample, fmt=plistlib.FMT_BINARY))

        result = run(str(source))
        assert result.returncode == 0, result.stderr
        assert output.is_file()
        cleaned = plistlib.loads(output.read_bytes())

        generic = cleaned["PlatformInfo"]["Generic"]
        smbios = cleaned["PlatformInfo"]["SMBIOS"]
        assert generic["SystemSerialNumber"] == "REDACTED-SERIAL"
        assert generic["MLB"] == "REDACTED-MLB"
        assert generic["SystemUUID"] == "REDACTED-UUID"
        assert generic["ROM"] == bytes(6)
        assert generic["SystemProductName"] == "MacPro7,1"
        assert smbios["BoardSerialNumber"] == "REDACTED-BOARD-SERIAL"
        assert smbios["ChassisSerialNumber"] == "REDACTED-CHASSIS-SERIAL"
        assert smbios["BIOSVendor"] == "Apple"
        assert cleaned["DeviceProperties"] == sample["DeviceProperties"]
        device_props = cleaned["DeviceProperties"]["Add"]["PciRoot(0x0)/Pci(0x1,0x0)"]
        assert device_props["ROM"] == bytes.fromhex("aabbccddeeff")
        assert device_props["SystemSerialNumber"] == "NON-IDENTITY-PROPERTY"
        assert device_props["MLB"] == "NON-IDENTITY-MLB"
        assert device_props["SystemUUID"] == "NON-IDENTITY-UUID"
        assert device_props["BoardSerialNumber"] == "NON-IDENTITY-BOARD"
        assert device_props["ChassisSerialNumber"] == "NON-IDENTITY-CHASSIS"
        assert cleaned["Kernel"] == sample["Kernel"]
        assert plistlib.loads(source.read_bytes()) == sample

        # The source path itself must never be accepted as an output.
        same_path = run(str(source), "-o", str(source), "--force")
        assert same_path.returncode != 0
        assert plistlib.loads(source.read_bytes()) == sample

        # Existing hard-link and symlink aliases must be rejected even with --force.
        alias = directory / "same-config.plist"
        os.link(source, alias)
        hardlink = run(str(source), "-o", str(alias), "--force")
        assert hardlink.returncode != 0
        assert plistlib.loads(alias.read_bytes()) == sample

        symlink_alias = directory / "symlink-config.plist"
        try:
            symlink_alias.symlink_to(source)
        except (OSError, NotImplementedError) as exc:
            # Windows commonly restricts symlink creation for non-admin users.
            print(f"Skipping symlink-alias check (symlinks unavailable): {exc}")
        else:
            symlink = run(str(source), "-o", str(symlink_alias), "--force")
            assert symlink.returncode != 0
            assert plistlib.loads(source.read_bytes()) == sample

        # --force must still work for a separate, existing destination.
        output.write_text("old output", encoding="utf-8")
        forced = run(str(source), "-o", str(output), "--force")
        assert forced.returncode == 0, forced.stderr
        assert plistlib.loads(output.read_bytes())["PlatformInfo"]["SMBIOS"]["BoardSerialNumber"] == "REDACTED-BOARD-SERIAL"

    print("OpenCore redactor: Generic and SMBIOS identity fields redacted; unrelated properties preserved")


if __name__ == "__main__":
    main()
