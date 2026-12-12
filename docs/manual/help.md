---
title: Help
intro: Install, update, back up and recover
---

<!-- SPDX-License-Identifier: GPL-3.0-only -->

## Install or update

1. Download the current `sillon-2.0.3.fwsc` from the [GitHub release](https://github.com/gtredlink/sillon/releases/tag/v2.0.3) or the [website](https://gtredlink.github.io/#firmwares).
2. Put the FM-1 in update mode: hold **OCT− + OCT+** for 5 seconds, or use the browser installer.
3. Flash the package. Sillon keeps the current project and save slots unless the release notes say otherwise.
4. After flashing, the splash screen shows **SILLON** and the version.

## Back up

The complete session is saved in Flash by **SAVE**. The `sillon-2.0.3.fwsc` package contains the firmware, not
your project; use the web installer's backup card or the `tools/fm1_install.py --backup` command to keep a copy
of your sounds, scenes and save slots.

## An install doesn't take

- Use a USB **data** cable straight into the computer.
- Close DAWs and M-UPGRADE, replug the FM-1 and try again.
- Nothing is written until the FM-1 has checked the whole package, so retrying is safe.
- Still stuck: hold **OCT− + OCT+** for 5 seconds to enter the chip's update mode, then flash M-VAVE's firmware
  with `m-flasher` and install Sillon again.

## An FM-1 that won't start

1. Hold **OCT− + OCT+** while powering on to enter update mode.
2. Flash M-VAVE's V16 or V15 package with `m-flasher`.
3. Install Sillon again.

## Send feedback {#send-feedback}

Ideas, bugs, a feature you would like, or a problem with an install: open an issue on
[GitHub](https://github.com/gtredlink/sillon/issues), or write to the address on the repository profile.
Please say which version (the splash screen shows it) and which FM-1 flash chip you have.

## Links

- [Sillon repository](https://github.com/gtredlink/sillon)
- [Firmware Hub card](https://thefirmwarehub.com/firmware/sillon/)
- [Complete English manual](../../SILLON_MANUAL_EN.md)
- [Manuel complet en français](../../SILLON_MANUAL.md)
