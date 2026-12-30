# Security policy

TinyEmu is a privacy-focused, noncommercial derivative of Tinydroid v0.11.5. It is experimental and does not safely isolate malicious APKs. The absence of upstream telemetry is not a malware certification.

- Install only builds from this repository's own successful CI runs; verify the SHA-256 manifest.
- Never disable antivirus or execute commands suggested by strangers in comments.
- Do not run as administrator; avoid shared host folders and sensitive accounts.
- Keep network and ADB disabled unless needed. An unauthenticated local ADB connection is not suitable for untrusted clients.
- Keep Windows and the host browser updated.
- For untrusted apps, use a separate isolated OS VM with networking and host integration disabled.

For issues introduced by TinyEmu, report a minimal reproduction in this repository without personal logs, credentials or working exploits. For issues in the upstream engine, consult the [original security policy](https://github.com/zhinea/tinydroid/blob/v0.11.5/SECURITY.md). Do not include passwords, session tokens or personal data in public reports.

License and upstream notices are retained in LICENSE and NOTICE.
