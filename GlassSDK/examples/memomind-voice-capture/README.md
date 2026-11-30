# MemoMind Voice Capture 0.1.0

Standalone native GlassSDK display proof of concept. Displays `Hello World` above
`SDK Ready` using Host LVGL. No phone plugin, microphone, backend, network,
recording, sensor, storage, or Bluetooth calls. App identity:
`com.rehoboam.memomind-voice-capture`.

The native GMP manifest and header require a positive uint32 package `version`.
The first build uses native revision `1`; `version_name: "0.1.0"` records the
application's semantic version as supplemental manifest metadata. The SDK does
not define semantic-version encoding, and Studio may display revision `1`.
No changes to the official package format or ABI are made.

Based on the official `lvgl_ui` example. Entry validates Host/LVGL ABI, descriptor
capacity, and required functions. UI is created only on start, partial failures
clean up immediately, stop removes children without deleting the Host root, and
the optional system-event helper yields visibility to telephone UI. On firmware
without that optional extension, the two labels remain visible as in SDK examples.
Objects align relative to the Host root, without fixed display dimensions.

## Build from repository root (Linux/macOS)

Requires Python 3.8+ with venv support, internet for the first dependency/toolchain
installation, and the complete official SDK repository layout.

```sh
python3 -m venv .venv-reh22
.venv-reh22/bin/python -m pip install -r GlassSDK/build-host/tools/requirements-review.txt
.venv-reh22/bin/python GlassSDK/build.py build --example lvgl_ui
.venv-reh22/bin/python GlassSDK/build.py build --example memomind-voice-capture
```

On Windows PowerShell, create the venv with `py -m venv .venv-reh22` and use
`.venv-reh22\Scripts\python.exe` instead. The SDK automatically installs pinned
CMake, Ninja and RISC-V GCC as needed. It verifies downloaded toolchain hashes;
no insecure-download option is used.

Output: `GlassSDK/build-host/.build/memomind-voice-capture/`, containing
`memomind-voice-capture.gmp`, `.review.json`, and `.review-source.enc`.
Keep this matching set together. Review encryption is not review approval.

Targeted lifecycle checks on Linux with system GCC:

```sh
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I GlassSDK/include validation/reh22/lifecycle.c -o /tmp/reh22-lifecycle
/tmp/reh22-lifecycle
```

These are native mock-Host checks, not RV32 simulation or physical-device proof.

## Desktop Studio and physical installation

Read `Studio/README.md`, `GlassSDK/docs/INSTALLATION.md` and
`PhoneSDK/docs/web-plugin/lan-install.md` at the pinned SDK revision.
This checkout includes Windows x64 EXE and macOS Universal DMG. Linux Studio is
only a placeholder; the official GitHub releases API returned no releases during
this run. No simulator screenshot, runtime validation, official developer-app ZIP,
installation QR or physical verification has been produced yet.

On an available Windows/macOS host, start the official Studio application,
Import workspace (repository root), refresh and select MemoMind Voice Capture.
Disable/clear the phone component. Verify both labels, runtime logs and stop/start,
then save a screenshot. Studio owns official developer-app ZIP export and QR.
A source/build handoff ZIP is not that installation ZIP.

The human CEO must perform account login and OTP only within the official
MemoMind interface. Current public installation docs specify official App >
Settings > Memo Lab > Developer Workbench > Scan to open app, but do not establish
this account's whitelist eligibility, exact login screen, or device authorization.
Confirm these in the installed App; do not bypass missing permissions.
Record App/firmware versions and redacted authorization evidence, never secrets.

Phone and Studio host must share a trusted LAN; the App must actively connect to
the glasses. Studio QR uses `mmapp+tcp://<LAN-IP>:<port>`, preferring port 18765 and
falling back to an available port. Use Studio's actual QR/address. There is no
published fixed expiry: availability depends on Studio running, current package
selection, address/port and LAN reachability. Do not expose this unauthenticated
TCP service publicly. Confirm reachability from the CEO's phone during import.

After official import/install, the CEO must confirm that both labels appear on
physical glasses. Final POC acceptance remains on REH-21. No v0.2 work is included.
