"""
IP-Boundary Security Guard for the Public `uma-hardware-starter` Repository
===========================================================================

Ensures zero multi-layer PCB layouts (`.kicad_pcb`), SMT pick-and-place BOMs/CPLs,
UMA-169 / Device 10 / CrownSurface designs, or patent files exist in this public repo.
"""

from __future__ import annotations

from pathlib import Path
import unittest


REPO_ROOT = Path(__file__).resolve().parent.parent


class TestPublicHardwareStarterGuard(unittest.TestCase):
    def test_no_pcb_gerbers_or_confidential_hardware(self) -> None:
        forbidden_exts = {".kicad_pcb", ".gbr", ".drl", ".csv", ".pdf"}
        forbidden_substrings = ("uma169", "uma64_rev0", "device10", "crownsurface", "patent", "pca9685")
        for p in REPO_ROOT.rglob("*"):
            if ".git" in p.parts or "tests" in p.parts:
                continue
            if p.is_file():
                self.assertNotIn(p.suffix.lower(), forbidden_exts, f"Forbidden file {p}")
                low = p.name.lower()
                for sub in forbidden_substrings:
                    self.assertNotIn(sub, low, f"Forbidden hardware filename {p}")
                if p.suffix.lower() in {".ino", ".md"}:
                    txt = p.read_text(encoding="utf-8").lower()
                    self.assertNotIn("pca9685", txt)
                    self.assertNotIn("crownsurface", txt)


if __name__ == "__main__":
    unittest.main()
