#!/usr/bin/env python3
"""Static privacy regression checks and optional built Windows package inspection.

This is deliberately narrow: no claim of malware-free code or full network isolation.
"""
import argparse
import hashlib
from pathlib import Path
import re
import sys
import unittest
import zipfile
import io

ROOT = Path(__file__).resolve().parents[1]
def read(path):
    return (ROOT / path).read_text(encoding="utf-8")

class PrivacyPolicy(unittest.TestCase):
    def test_original_sender_deleted(self):
        for path in ["java/tinydroid/Stats.java", "host/src/tally.rs", "core/src/fall.rs"]:
            self.assertFalse((ROOT / path).exists(), path)
        patterns = re.compile(r"us\.i\.posthog\.com|/i/v1/analytics/events|TINYDROID_STATS|tinydroid\.stats|(?-i:tally::)|Stats\.(?:send|untold|can)\(|stats-told|stats-sent", re.I)
        for directory in ["host/src", "core/src", "java", "apps", ".github/workflows"]:
            for p in (ROOT / directory).rglob("*"):
                if p.is_file() and p.suffix in {".rs", ".java", ".yml", ".yaml", ".sh"}:
                    self.assertIsNone(patterns.search(p.read_text(encoding="utf-8", errors="replace")), str(p.relative_to(ROOT)))

    def test_safe_network_defaults(self):
        main = read("host/src/main.rs")
        self.assertIn("net: false", read("core/src/machine.rs"))  # embedded engine remains fail-closed
        self.assertIn("cfg: Config { net: true, ..Config::default() }", main)  # desktop CLI defaults to on
        self.assertIn('"--no-net" => { o.cfg.net = false; i -= 1; }', main)
        self.assertIn('if session_net.get() { "--net" } else { "--no-net" }', main)
        self.assertIn('if o.offline { "--offline" } else if o.cfg.net { "--net" } else { "--no-net" }', main)
        self.assertIn("if o.offline { o.cfg.net = false; }", main)
        self.assertNotIn("o.cfg.net = !off", main)
        self.assertNotIn('o.adb = Some(5555); } }', main)
        self.assertIn("if o.adb.is_none() { o.afds = None; }", main)
        self.assertIn("self.net.on && web::tell(cmd)", main)
        self.assertIn('session_net = std::cell::Cell::new(o.cfg.net)', main)
        self.assertIn('else if w::yes("TinyEmu: enable network', main)
        self.assertIn("if o.offline { w::say", main)
        self.assertNotIn('disk::text(format!("{d}\\\\network"))', main)
        self.assertIn("Ipv4Addr::LOCALHOST", read("host/src/adb.rs"))
        self.assertIn("Ipv4Addr::LOCALHOST", read("host/src/serve.rs"))
        self.assertIn('o.cfg.net => { let u = &s[4..]', main)

    def test_browser_safeguards(self):
        for path in ["host/src/web.rs", "host/src/win/browser.rs", "host/src/win/web.rs"]:
            text = read(path)
            for flag in ["--no-sandbox", "--disable-client-side-phishing-detection", "--do-not-de-elevate", "--use-mock-keychain", "--password-store=basic", "--renderer-process-limit=1"]:
                self.assertNotIn(flag, text, path)
            self.assertNotIn('password_manager_leak_detection', text, path)

    def test_release_scope_and_license(self):
        for path in (ROOT / ".github/workflows").glob("*.yml"):
            self.assertNotIn("secrets.", path.read_text(), str(path))
        workflow = read(".github/workflows/tinyemu-windows.yml")
        self.assertEqual(workflow.count("contents: write"), 1)
        self.assertIn("needs: test-windows", workflow)
        self.assertIn("name: TinyEmu-Windows-tested", workflow)
        self.assertIn("sha256sum --check SHA256SUMS", workflow)
        installer = read("installer/TinyEmu.iss")
        self.assertIn("PrivilegesRequired=lowest", installer)
        self.assertIn("ArchitecturesAllowed=x64os", installer)
        self.assertNotIn("[UninstallDelete]", installer)
        self.assertNotIn("[Code]", installer)
        self.assertTrue((ROOT / "LICENSE").is_file())
        self.assertTrue((ROOT / "NOTICE").is_file())
        self.assertIn("Required Notice: Copyright The Tinydroid Authors", read("LICENSE"))

def verify_zip(path: Path):
    forbidden = [b"us.i.posthog.com", b"/i/v1/analytics/events", b"tinydroid.stats", b"Ltinydroid/Stats;", b"TINYDROID_STATS"]
    with zipfile.ZipFile(path) as z:
        names = z.namelist()
        exes = [n for n in names if n.endswith(".exe")]
        assert len(exes) == 1 and "/TinyEmu-v" in exes[0], exes
        assert not any(n.endswith((".apk", ".apks")) and "/check/" in n for n in names), "Test APKs must be in separate archive"
        assert any(n.endswith("/LICENSE.txt") for n in names)
        assert any(n.endswith("/NOTICE.txt") for n in names)
        dex = [n for n in names if n.endswith("/tinydroid.dex")]
        home = [n for n in names if n.endswith("/home.apk")]
        assert dex and home, "Android runtime and launcher must be packaged"
        payloads = [(n,z.read(n)) for n in exes + dex]
        for n in home:
            with zipfile.ZipFile(io.BytesIO(z.read(n))) as apk:
                payloads += [(n+":"+m, apk.read(m)) for m in apk.namelist() if m.endswith(".dex")]
        for name, data in payloads:
            for marker in forbidden:
                assert marker.lower() not in data.lower(), f"Unexpected telemetry marker {marker!r} in {name}"
                assert marker.decode().encode("utf-16le").lower() not in data.lower(), f"Unexpected UTF-16 telemetry marker in {name}"
    print("Package source-policy markers: PASS")
    print(f"SHA256 {hashlib.file_digest(path.open('rb'), 'sha256').hexdigest()}  {path.name}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--zip", type=Path)
    args = parser.parse_args()
    result = unittest.TextTestRunner(verbosity=2).run(unittest.defaultTestLoader.loadTestsFromTestCase(PrivacyPolicy))
    if not result.wasSuccessful():
        sys.exit(1)
    if args.zip:
        verify_zip(args.zip)
