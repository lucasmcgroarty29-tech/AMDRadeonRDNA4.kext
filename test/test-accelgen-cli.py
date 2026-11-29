#!/usr/bin/env python3
"""Check accelgen's explicit KDK and staged-output command-line safeguards."""
from __future__ import annotations

import os
import subprocess
import sys
import tempfile
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
GENERATOR = ROOT / "tools" / "gen" / "accelgen.py"


def run(*args: str, home: Path) -> subprocess.CompletedProcess[str]:
    env = os.environ.copy()
    env["HOME"] = str(home)
    return subprocess.run(
        [sys.executable, str(GENERATOR), *args],
        check=False,
        capture_output=True,
        text=True,
        env=env,
    )


def main() -> None:
    with tempfile.TemporaryDirectory() as temp:
        home = Path(temp)
        output = home / "generated"

        missing_arg = run(home=home)
        assert missing_arg.returncode == 2
        assert "--kdk" in missing_arg.stderr

        missing_path = run("--kdk", str(home / "missing.kdk"), "--output-dir", str(output), home=home)
        assert missing_path.returncode != 0
        assert "KDK directory does not exist" in missing_path.stderr
        assert not output.exists(), "invalid KDK must not create an output tree"

        # Tilde expansion should resolve a real path under HOME before validation.
        tilde_kdk = home / "KDK"
        tilde_kdk.mkdir()
        tilde_path = run("--kdk", "~/KDK", "--output-dir", "~/generated", home=home)
        assert tilde_path.returncode != 0
        assert "KDK has no System/Library/Extensions" in tilde_path.stderr
        assert not output.exists(), "an incomplete KDK must not create an output tree"

        # Even if the Extensions directory exists, a missing framework binary
        # must not leave an empty staging tree behind.
        incomplete = home / "Incomplete.kdk"
        (incomplete / "System" / "Library" / "Extensions").mkdir(parents=True)
        incomplete_run = run("--kdk", str(incomplete), "--output-dir", str(output), home=home)
        assert incomplete_run.returncode != 0
        assert not output.exists(), "failed KDK inspection must not leave an output tree"

    print("accelgen CLI: explicit KDK required; KDK paths validated; output staging is deferred")


if __name__ == "__main__":
    main()
