# Sharing an OpenCore config safely

The active `EFI/OC/config.plist` is useful for diagnosing early PCI and ACPI boot stalls. Before sharing it, copy the file away from the EFI and redact its SMBIOS identity fields.

## Windows

1. Copy `EFI/OC/config.plist` from the EFI USB into a normal folder, for example `C:\\Users\\YourName\\Documents\\opencore-review\\config.plist`. Do not edit the live EFI.
2. Open PowerShell in the repository folder (or download the script) and run it against the copied file:

   ```powershell
   py -3 tools/rig/redact-opencore.py "C:\\Users\\YourName\\Documents\\opencore-review\\config.plist"
   ```

3. The script creates `config.redacted.plist` beside that copied file. It never writes to the original EFI config.
4. Open the redacted file and check that the configuration entries remain intact. Attach only the redacted copy.

The redactor changes `PlatformInfo.Generic.SystemSerialNumber`, `MLB`, `SystemUUID`, and `ROM`, plus `PlatformInfo.SMBIOS.BoardSerialNumber` and `ChassisSerialNumber`. The six-byte `ROM` data value is replaced with six zero bytes. Redaction is scoped to these identity fields under `PlatformInfo`; unrelated device properties, ACPI entries, kernel patches, boot arguments, and quirks are preserved.

## Important

- Keep the original EFI and a known-good recovery copy unchanged.
- Do not share the unredacted config, EFI folder, or any file containing your real SMBIOS identity.
- Redaction is deliberately narrow. Check the output for any other personal information before sharing.
- A redacted config is for static review, not for booting. Keep using your original config on the machine.

## Boot-path audit report

After making a redacted copy, generate a compact report of the settings most relevant to an early boot stall:

```powershell
py -3 tools/rig/inspect-opencore.py "C:\\Users\\YourName\\Documents\\opencore-review\\config.redacted.plist" > opencore-audit.txt
```

The report includes boot arguments, ACPI entries, kernel patch metadata and byte patterns, enabled kext entries, kernel quirks, selected UEFI settings, and device-property names. It deliberately omits SMBIOS serial, MLB, board serial, chassis serial, UUID and ROM values.

This is a review aid, not a substitute for `ocvalidate` from the matching OpenCore release. Check the report before sharing it because boot arguments and patch byte patterns are included.
