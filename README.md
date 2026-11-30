# MemoMind Voice Capture 0.1.0

Native GlassSDK proof of concept displaying **Hello World** and **SDK Ready**.
No microphone, backend, phone plugin or internet dependency for display.
Native package revision is `1`; semantic version is `0.1.0`.

## Import the existing build on Windows

1. Download the [pinned handoff archive](https://github.com/agent-jack-lgtm/memomind-voice-capture/archive/098d9584498e1b48a2864f312fdee2238e3006f0.zip), then extract it into a fresh directory. This snapshot includes the verified extraction fix and sanitized logs. Avoid branch-tip downloads for installation.
2. Open PowerShell in the extracted directory and run `.\Extract-Build.ps1`. The script verifies the decoded ZIP against the published SHA-256 before writing and extracting it locally.
3. In the official MemoMind Desktop Studio select **Import package**, then choose `prebuilt/import/memomind-voice-capture.gmp`. Keep its matching review files and `manifest.json` beside it. Leave the phone component disabled/unselected.
4. Preview both labels and stop/start. Use Studio's official export/QR workflow to install through the MemoMind App. The included build ZIP is a transfer archive; it is **not** a Studio-exported installation ZIP.

The prebuilt ZIP is stored as base64 so this repository can preserve its exact binary bytes through the publishing interface. `Extract-Build.ps1` creates the ordinary files Studio imports. No rebuild is needed for import.

Before running the script, verify you downloaded the exact commit linked above. The expected build ZIP SHA-256, also recorded independently on REH-22, is `34e49e5fd2794e6c023924bfd2ab34e23d13cbcefe1ab9d440a488f4d5ceb4a0`. Bundled checksums detect corruption; they do not authenticate a substituted script or publisher. Respect the local PowerShell policy; no bypass is required by these instructions.

GMP SHA-256: `789d3ee1b3233950cf912a190229f6a5be9508bfac1fa70732ad88fe414825a8` (964 bytes). All four input file checksums are in `evidence/artifact-checksums.json` and inside the ZIP.

Keep Studio and the phone on the same trusted LAN, with the official App actively connected to the glasses. Use **Settings > Memo Lab > Developer Workbench > Scan to open app** with Studio's actual QR/address. QR reachability depends on the running Studio, selected package, firewall and LAN; no fixed expiry is documented. The official LAN channel has no TLS, authentication or signatures: an attacker on the path can replace both package and digest. Restrict Studio access to the intended phone with host firewall rules, avoid shared/guest networks and public forwarding, and stop sharing after import. Native plugins have no MPU sandbox and can address firmware memory; install only trusted, reviewed packages. Review-source encryption is confidentiality, not approval or publisher authentication.

## Reproduce the build

SDK commit: `fc11250cc2e302977df60338089f3c4c2400d8cf`.
Original application source commit in that SDK checkout: `0e2a03fce0f34a0206d08b9b2dd486ae66102cff`.
This repository publishes the application files, lifecycle fixture and patch; the SDK and Studio remain upstream dependencies.

From this repository's root, in Windows PowerShell:

```powershell
git clone https://github.com/memomind-open/plugin-open-platform.git sdk
git -C sdk checkout fc11250cc2e302977df60338089f3c4c2400d8cf
$patchPath = (Resolve-Path -LiteralPath .\evidence\source.patch).Path
git -C sdk apply $patchPath
Set-Location sdk
py -m venv .venv-reh22
.\.venv-reh22\Scripts\python.exe -m pip install -r GlassSDK/build-host/tools/requirements-review.txt
.\.venv-reh22\Scripts\python.exe GlassSDK/build.py build --example lvgl_ui
.\.venv-reh22\Scripts\python.exe GlassSDK/build.py build --example memomind-voice-capture
```

Output is `sdk/GlassSDK/build-host/.build/memomind-voice-capture/`. On Linux/macOS use `python3` to create the venv and `.venv-reh22/bin/python` for its interpreter. First build downloads the pinned compiler/toolchain with hash checks. Review-source encryption is randomized, so independently rebuilt review sidecars need not have identical hashes; keep each build's matching set together.

On Linux, from the patched SDK root, the existing mock-Host lifecycle fixture can be run with:

```sh
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -I GlassSDK/include validation/reh22/lifecycle.c -o /tmp/reh22-lifecycle
/tmp/reh22-lifecycle
```

## Verification and limits

Official LVGL example build, application build and native mock-Host lifecycle checks passed on Linux. Logs and environment versions are in `evidence/`. Current public log exports replace checkout/cache prefixes with `<sdk-workspace>` and `<toolchain-cache>`. Earlier Git history retains non-secret workspace metadata; history has not been rewritten.
Windows build commands follow the SDK documentation; they were not executed on this Linux host. The extraction script was exercised in PowerShell 7 on Linux, including a path with spaces and brackets and rejection of corrupted input. Windows PowerShell and Desktop Studio remain untested.
Simulator display and physical-glasses execution remain unverified. No installation QR or official Studio-exported installation ZIP is claimed. Scope ends at v0.1.

The original source README/patch preserve the first build record. This root README describes the subsequent Windows handoff.

Upstream documentation at the pinned commit: [Studio](https://github.com/memomind-open/plugin-open-platform/blob/fc11250cc2e302977df60338089f3c4c2400d8cf/Studio/README.md), [installation](https://github.com/memomind-open/plugin-open-platform/blob/fc11250cc2e302977df60338089f3c4c2400d8cf/GlassSDK/docs/INSTALLATION.md).

## License

The upstream license notice is preserved in `LICENSE`. SDK-derived material remains subject to the MemoMind Open Platform Terms referenced there; no additional open-source license is granted by this repository. Redistribution rights under the linked terms have not been independently established; the responsible human should verify them before broader redistribution.
