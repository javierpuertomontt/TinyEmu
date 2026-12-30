# Privacy / Privacidad de TinyEmu

TinyEmu is a noncommercial derivative of Tinydroid v0.11.5. The original project used optional daily telemetry. In this derivative, the sending code, queue writer, persistent telemetry identifier, crash classifier, telemetry settings, and build-time secret have been removed. No settings dialog or environment variable can enable that original mechanism. The old CLI switches `--no-stats` and `--no-telemetry` are accepted as no-ops for compatibility.

## Local data

The local `storage` directory contains APKs, app data, caches, Android settings and diagnostic logs. These can include app names, paths, URLs and exception details. They are not uploaded by the removed telemetry mechanism. Avoid sharing logs with secrets. Windows account storage retains the original OS-backed protection; other app data is not guaranteed encrypted. Extract this fork into a new directory and do not reuse upstream storage. Legacy telemetry queues, if manually copied, are not read by the fork's telemetry code (there is none) and remain hidden from normal guest file access.

## Network and external software

Network is on by default in the desktop executable on both Windows and Linux. The Windows toolbar can disable it for the current session and asks for confirmation before re-enabling. A fresh launch resets the setting to on. `--no-net` starts with network off but permits re-enabling; `--net` explicitly enables it. `--offline` overrides `--net` and locks off device network for the session. When disabled, the host rejects embedded-browser commands and app requests to launch an external browser. Thus embedded HTML/WebViews require network to be enabled even if they present local content. This is a product-level policy, not an OS firewall or a guarantee against exploitation.

When enabled, installed APKs can make connections to the internet and local network, including some services on the host. The Chrome/Chromium or WebView2 engine may use its own connections and diagnostics. The fork does not log in to or control those third-party services' privacy policies.

ADB is off unless `--adb` is requested. It listens on localhost, but its protocol does not authenticate local clients. It can expose device data to other local processes. Host folder sharing requires `--share` and clipboard import requires a deliberate paste. Do not share sensitive directories.

## Limits

This compatibility layer is NOT a hardened sandbox, virtual machine, antivirus or security guarantee. Only use trusted APKs, a normal Windows account, and an up-to-date browser. For unknown applications, prefer a separate OS-isolated VM, with networking, clipboard and host folders disabled. The EXE is not code-signed. Source checks and functional tests are not a complete security audit. Never disable Microsoft Defender to make an alert disappear.
