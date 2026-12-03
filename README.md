<div align="center">

# Quotamon

**Your AI subscription quotas. A screen of their own.**

Codex · Cursor · Copilot · Claude · Grok<br>
A 7-inch desk display with pixel companions and quota bars.

[![Build](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml)
[![ESP32-S3](https://img.shields.io/badge/ESP32--S3-800%C3%97480-70e4bf?labelColor=111e2a)](firmware)
[![LVGL](https://img.shields.io/badge/LVGL-8.4-65bbff?labelColor=111e2a)](native)
[![BLE](https://img.shields.io/badge/Orca-BLE-bca3ff?labelColor=111e2a)](orca-integration)
[![License](https://img.shields.io/badge/License-MIT-91a6b8?labelColor=111e2a)](LICENSE)

<details>
<summary><strong>English</strong> · 16 languages</summary>

**English** · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [Deutsch](README.de.md) · [हिन्दी](README.hi.md) · [Español](README.es.md) · [العربية](README.ar.md)<br>
[Français](README.fr.md) · [বাংলা](README.bn.md) · [Português](README.pt.md) · [Bahasa Indonesia](README.id.md) · [اردو](README.ur.md) · [Русский](README.ru.md) · [Naijá](README.pcm.md) · [العربية المصرية](README.ar-EG.md)

</details>

[Open in my browser language](https://cdn.jsdelivr.net/gh/guyster323/ESP32_7inch_Quotamon@main/assets/readme/language.html) · [Quick start](#quick-start) · [What's New](#whats-new) · [Changelog](#changelog) · [Portable setup](docs/PORTABLE_BRIDGE.md) · [Firmware upload](docs/UPLOAD.md) · [Architecture](docs/ARCHITECTURE.md)

<a href="assets/readme/en/quotamon-demo.mp4">
  <img src="assets/readme/en/quotamon-demo.gif" width="1000" alt="Quotamon English demo: animated characters, reset ticket details, home language selection, direct time-entry keypad and screen-off schedule">
</a>

<sub>Three Codex accounts + Cursor + Copilot · 24-second loop of the current UI · <a href="assets/readme/en/quotamon-demo.mp4">Play the video</a> · <a href="assets/readme/en/quotamon-display.png">Still image</a></sub>

</div>

The UI and character motion use **the actual LVGL code shared with the board**. Values are illustrative. The device bezel, touch indicators, screen-off and wake behavior are presentation simulations. This is not hardware footage.

The demo shows the reset ticket list, home language selector, four-digit time entry and scheduled backlight. [Media generation and verification](docs/README_MEDIA.md)

<details>
<summary>MP4 demos in all 16 languages</summary>

[한국어](assets/readme/quotamon-demo.mp4) · [简体中文](assets/readme/zh-CN/quotamon-demo.mp4) · [日本語](assets/readme/ja/quotamon-demo.mp4) · [English](assets/readme/en/quotamon-demo.mp4)<br>
[Deutsch](assets/readme/de/quotamon-demo.mp4) · [हिन्दी](assets/readme/hi/quotamon-demo.mp4) · [Español](assets/readme/es/quotamon-demo.mp4) · [العربية](assets/readme/ar/quotamon-demo.mp4)<br>
[Français](assets/readme/fr/quotamon-demo.mp4) · [বাংলা](assets/readme/bn/quotamon-demo.mp4) · [Português](assets/readme/pt/quotamon-demo.mp4) · [Bahasa Indonesia](assets/readme/id/quotamon-demo.mp4)<br>
[اردو](assets/readme/ur/quotamon-demo.mp4) · [Русский](assets/readme/ru/quotamon-demo.mp4) · [Naijá](assets/readme/pcm/quotamon-demo.mp4) · [العربية المصرية](assets/readme/ar-EG/quotamon-demo.mp4)

</details>

## Glance first. Touch for more.

Account count is flexible: **one full-width card, two or three columns, a 2×2 grid for four, and a 3+2 grid for five**. An empty selection shows setup guidance; six or more accounts use pages. [Layout previews and touch checks](docs/README_MEDIA.md#선택한-계정-수별-배치)

| Five accounts at a glance | Know when quotas reset | Know how fresh the data is |
|---|---|---|
| Three Codex accounts alongside Cursor and Copilot. Page through up to 20 accounts. | Five-hour and weekly schedules together, with one shared reset for Cursor. | Display refresh and provider collection time are shown separately. |

| Pixel companions with a purpose | Details one touch away | Keep your existing Orca |
|---|---|---|
| Six states: normal, caution, critical, exhausted, offline and stale. | Open every quota pool, choose accounts and adjust display settings. | A portable Windows tray app supplies data over BLE. Node and .NET are included. |

Quota numbers appear white over the filled bar and dark over its empty portion. Remaining quotas at **20% or less** trigger caution; **10% or less** trigger a critical state. Unknown and unlimited values remain distinct.

## On the current display

On Codex home cards and the web dashboard, `Reset Tickets n ea` shows the total, with the next two expiries on the line below. For example, `Ticket1 14h+ | Next 1d+`. On the LCD, touch the card and scroll through every ticket with its remaining days, hours and minutes.

The white fill on each plan bar shows the fraction of time remaining. Codex uses `5H` for five hours and `W` for seven days. Cursor and Copilot show a single `M` bar for 30 days. Cursor lists the **Cursor Models** and **Other Models** quotas.

| Home with reset credits and plan time | Codex detail |
|:---:|:---:|
| [![Home with reset credits and plan time remaining](visuals/ui-consistency/home.png)](visuals/ui-consistency/home.png) | [![Codex detail with a scrollable reset ticket list](visuals/ui-consistency/detail-credits.png)](visuals/ui-consistency/detail-credits.png) |

<details>
<summary>More screens: settings, pairing and the PC companion</summary>

| LCD preferences | Account selection on the PC |
|:---:|:---:|
| ![LCD settings](visuals/native/04-settings.png) | ![Portable account settings](visuals/portable/02-accounts-mock.png) |
| Start BLE pairing | Compare the numbers |
| ![BLE onboarding](visuals/native/15-ble-onboarding.png) | ![Numeric comparison](visuals/native/16-ble-confirmation.png) |

These are mock examples rendered by the product UI. Physical upload, pairing, data transfer and display startup were checked separately; see the [verification record](docs/VERIFICATION.md).

</details>

## How it connects

```mermaid
flowchart LR
    A[Existing Orca<br/>Accounts and usage cache] --> B[Quotamon portable<br/>Windows tray app]
    B <-->|Encrypted BLE| C[ESP32-S3<br/>7-inch touch display]
    D[Paired phone<br/>Native Bluetooth settings] <-->|Authenticated BLE link| C
```

ESP32 handles rendering and touch. A **nearby PC running Orca and the portable bridge** supplies subscription data. No Wi-Fi or on-device web login is required. Orca stays unmodified, and account credentials remain on the PC.

Default snapshot interval: **60 seconds**. Heartbeat: **10 seconds**. A disconnect or **35 seconds** without valid traffic clears display data. Provider collection has its own schedule, so a healthy BLE link never makes old source data look fresh.

## Quick start

1. **Prepare the board.** The target is **Waveshare ESP32-S3-Touch-LCD-7 Rev1.2, 800×480**. Follow the [firmware upload guide](docs/UPLOAD.md).
2. **Run the portable app.** Download `Quotamon-Portable-win-x64-preview` from a successful [Windows Actions build](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml), extract the entire inner ZIP, and run **Quotamon.exe**. GitHub sign-in is required to download artifacts.
3. **Choose your accounts.** Start your existing Orca, then save the account selection, aliases, plans and order in the settings page.
4. **Connect over BLE.** Start pairing on the display, find it from the PC, and approve matching six-digit numbers on both screens. Saved devices reconnect automatically.

Requires Windows 10 2004 or later / Windows 11, x64 and Bluetooth LE. Keep the portable folder intact. Enable Windows login startup in tray settings. If pairing fails before showing numbers, use the [Windows native pairing recovery steps](docs/PORTABLE_BRIDGE.md).

## Languages and scheduled screen-off

Choose from 16 languages on the home screen of the portable web UI or the ESP32. This page is the English guide. Open another language from the list above, or use **Open in my browser language**. You can also change the language under **Settings → Language → Save**. The connected screens share the same setting.

Under **Settings → Screen-off schedule**, set daily off/on times. The default is **disabled, 23:00–07:00**. The schedule uses the PC's local time and switches off the backlight while BLE and data reception continue. Touch the dark display to wake it for **five minutes**.

On the ESP32, **tap a time → enter four digits → OK → Save**. For example, `0730` enters `07:30`. The `−` and `+` buttons still adjust it in 15-minute steps.

[Settings, clock sync, fonts and verification](docs/LANGUAGES_AND_SCREEN_SCHEDULE.md) · [English web settings](visuals/locales/web-en.png) · [Japanese LCD preview](visuals/locales/lcd-ja-home.png)

## Paired-phone screen control

Pair **one PC and one phone** directly with the board. The PC sends usage; the phone’s authenticated connection controls presence. On the LCD, open **BLE connection → Phone presence → Register phone**, select Quotamon in the phone’s native Bluetooth settings, and approve matching numbers on both screens. Registration, deletion and the sensing switch are saved on the board. The PC settings page shows connection status.

- After the registered phone disconnects, keep the screen on for **60 seconds**, then switch it off. An authenticated automatic reconnect wakes it.
- The screen-off schedule takes priority over phone presence. Touching the dark LCD wakes it at the saved brightness for **five minutes**.
- No phone app, phone-advertisement scan, name/alias matching, PC-based phone sensing or Wi-Fi is used. Phone and PC links have separate roles; the phone cannot access quota data.
- Fold7 native auto-reconnect uses the consumer-control HID profile accepted during testing. It defines no keyboard/mouse collection and sends no automatic input. The PC currently displays the generic name **“Paired phone.”**

Fold7 native pairing, normal phone input, a 30-minute locked connection and one actual departure/return were verified. The screen-control build passed Bluetooth-off → 60-second screen-off, automatic wake and five-minute touch wake. The latest migration build passed retained bonds, quota ACK, five-account display recovery and PC phone-status display. **Physical schedule priority, local-toggle persistence after reboot, PC-completely-off operation and other remaining integration checks are still unverified.**

| LCD reconnect grace | PC phone status |
|:---:|:---:|
| ![LCD presence grace, simulated](visuals/paired-presence/lcd-ko-grace.png) | ![PC paired status, simulated](visuals/paired-presence/web-en.png) |

These previews use simulated data rendered by the actual product UI. [Usage and test limits](docs/BLE_PRESENCE.md) · [Latest hardware evidence](docs/ble-paired-migration-hardware.json) · [Implementation plan](docs/BLE_PAIRED_PRESENCE_PLAN.md)

## Meet the pixel crew

| Codex | Cursor | Copilot | Claude | Grok |
|:---:|:---:|:---:|:---:|:---:|
| <img src="assets/providers/codex/idle_00.png" width="88" alt="Codex pixel companion"> | <img src="assets/providers/cursor/idle_00.png" width="88" alt="Cursor pixel companion"> | <img src="assets/providers/copilot/idle_00.png" width="88" alt="Copilot pixel companion"> | <img src="assets/providers/claude/idle_00.png" width="88" alt="Claude pixel companion"> | <img src="assets/providers/grok/idle_00.png" width="88" alt="Grok pixel companion"> |

Companions blink, breathe and make small gestures on both home cards and account details. Their movements follow quota/source state, with separate timing for each account.

[![Character animation from the actual shared LVGL renderer](visuals/native/character-animation.gif)](visuals/native/character-animation.gif)

| State | Movement |
|---|---|
| Normal | Blinks, expression changes, breathing and occasional small leans or hops |
| Caution / critical | Looking from side to side / occasional brief shaking |
| Exhausted / unknown | Slow breathing in a tired or offline pose |
| Stale | Stale expression and occasional side-to-side movement |

Restored 24 additional F108pro expressions and added native LVGL eyelids for Copilot. **Lossless palette storage expands the set from 30 to 54 images while reducing asset bytes from 855,360 to 521,289—about 39%.** One 100ms timer updates visible characters; settings and pairing pages pause it.

The latest paired-presence firmware uses **59.2% of its app partition** and **16.9% of static RAM capacity**. The flashed image is 4,929,840 bytes. Shared CJK glyphs and localized UI subsets reduce font storage while retaining all five UI languages.

| Latest physical samples | Five accounts, PC + phone, 75.139s / six samples |
|---|---:|
| CPU utilization: two-core mean, sample range | **6.55–7.96%** |
| Actual LVGL refresh rate, sample range | **7.199–8.798fps** |
| Free PSRAM | **1,973,524 bytes (about 1.88MiB)** |

Free internal RAM stayed at 108,167–108,195 bytes during this short window. This is not a long-duration leak test. FPS counts actual content updates, not LCD scan frequency. [Latest build](docs/ble-paired-migration-build.json) · [Physical evidence and limits](docs/ble-paired-migration-hardware.json) · [Earlier measurements](docs/RUNTIME_METRICS.md). The GIFs use illustrative data and are renderer output, not hardware footage.

[Detail GIF](visuals/native/character-detail-animation.gif) · [State GIF](visuals/native/character-states-animation.gif) · [Implementation, resources and hardware rollout](docs/CHARACTER_ANIMATION.md)

| Provider | Source data | Account coverage |
|---|---|---|
| Codex | Orca five-hour and weekly limits, plus reset-credit expiry | Default + managed accounts |
| Claude | Orca weekly and additional model limits | Default + managed accounts |
| Cursor | Cursor Models · Other Models | Current active account |
| Grok | Quota pools exposed by Orca | Current active account |
| Copilot | Quota SDK from the Windows Copilot CLI, including a global npm install and the GitHub Copilot CLI path | Current CLI account · experimental |

Quota is never inferred from account count or a plan name. Copilot **session usage and monthly allowance are separate**. SDK request units still need independent AIC verification; a 6,500-credit allowance is not assumed for every plan. See [source research and limits](docs/RESEARCH.md).

## Implementation and verification

This is a **development preview**. Beyond the shared LVGL UI and portable bridge, physical firmware upload, pairing and reconnect have been checked.

| Scope | Evidence |
|---|---|
| Software | 52 TypeScript tests, eight CTest suites including actual BLE transport with a simulated host/store, and 16-language LCD/web checks |
| Character animation | Five providers × six states, 40 page cycles, unchanged pixels outside sprite regions and 54 lossless assets verified. All 380 rendered frames match before/after compression |
| Live data | Three Codex accounts and Cursor from unmodified Orca 1.4.224, plus the existing Copilot SDK account |
| Hardware | Full backup, application upload and readback verification; bootloader, partitions and pairing NVS preserved |
| Connection and display | Saved PC/phone bonds retained; Fold7 native pairing/locked30min/automatic return; screen-control and touch-wake hardware checks; latest migration build quota ACK and five-account/phone-status recovery. Remaining hardware scenarios are listed above |

Refresh timestamps and compact reset layouts were checked in the native renderer. Individual on-device text layouts, extended operation and every recovery scenario have not all been verified. The [verification record](docs/VERIFICATION.md) separates these boundaries.

## What's New

### 2026-11-18 — Home controls and 16 languages

The home **Refresh** and **Settings** buttons are 36px tall and sit at least **16px** above the first card. A language selector shares that row. On the PC dashboard, the language selector and refresh button use the same 36px height and 13px type.

Choosing a language on the portable web or ESP32 **home screen** saves it immediately. Alongside Korean, the display supports English, Simplified Chinese, Japanese, Hindi, Spanish, Arabic, French, Bengali, Portuguese, Indonesian, Urdu, Russian, German, Nigerian Pidgin and Egyptian Arabic. Arabic and Urdu read right to left. Hindi, Bengali and Arabic script are shaped for the LCD. [Languages and fonts](docs/LANGUAGES_AND_SCREEN_SCHEDULE.md)

| Korean home | Arabic home |
|:---:|:---:|
| [![Korean home with the language selector and compact refresh and settings buttons](visuals/locales/lcd-ko-home.png)](visuals/locales/lcd-ko-home.png) | [![Arabic home reading right to left](visuals/locales/lcd-ar-home.png)](visuals/locales/lcd-ar-home.png) |

| Hindi home |
|:---:|
| [![Hindi home with shaped text](visuals/locales/lcd-hi-home.png)](visuals/locales/lcd-hi-home.png) |

These frames use illustrative data in the real LVGL renderer.

### 2026-11-18 — Codex reset tickets and plan bars

Codex now shows the ticket count on LCD home cards and the PC dashboard, including a count of zero when the source reports it. Expiry text runs from red at zero minutes to green at 14 days. LCD detail shows the full ticket list in its own scroll area.

Plan reset bars fill in proportion to the remaining time and use dark lettering over the white fill. The home footer shows the connection and last refresh on one line.

| Five-account home | Codex detail |
|:---:|:---:|
| [![Five-account home with reset credits and plan time](visuals/ui-consistency/home.png)](visuals/ui-consistency/home.png) | [![Codex detail with a scrollable reset ticket list](visuals/ui-consistency/detail-credits.png)](visuals/ui-consistency/detail-credits.png) |

| Three Codex accounts | PC dashboard |
|:---:|:---:|
| [![Three Codex accounts with distinct reset credits](visuals/ui-consistency/home-three-accounts.png)](visuals/ui-consistency/home-three-accounts.png) | [![PC dashboard showing the same reset-credit lines as the LCD](visuals/portable/01-dashboard-mock.png)](visuals/portable/01-dashboard-mock.png) |

These frames use illustrative data in the real LVGL renderer and web UI. Only the application partition was uploaded; the bootloader, partitions and pairing NVS were left in place. [Display rules](docs/UI_CONSISTENCY.md) · [Hardware upload record](docs/ui-no-credit-badge-build.json)

## Changelog

### 2026-12-03 — Codex reset tickets and localized demos

- Published the Codex reset ticket total and the two nearest expiries on LCD home cards and the PC dashboard. LCD detail has a scrollable expiry list, and plan bars show the time remaining in each reset window. [Display rules](docs/UI_CONSISTENCY.md)
- Updated the README, screenshots, GIF and MP4 demos in all 16 display languages. [Media details](docs/README_MEDIA.md)

### 2026-11-18 — Home control spacing and 16 languages

- Home Refresh and Settings buttons are 36px tall, with at least 16px before the first card. The PC dashboard language selector and refresh button match that height. [What's New](#whats-new)
- The home screen saves any of 16 languages immediately. Arabic and Urdu run right to left; Hindi, Bengali and Arabic script are shaped on the LCD. [Languages and screen schedule](docs/LANGUAGES_AND_SCREEN_SCHEDULE.md)
- Added the reset ticket total, scrollable LCD expiry list and progress bars for the plan reset windows. [Display rules](docs/UI_CONSISTENCY.md)

### 2026-11-17 — Codex reset credits, plan countdowns and Copilot CLI discovery

- Added Codex reset credit countdowns and removed the duplicate home-title badge.
- The Windows GitHub Copilot CLI install path is recognized, not only a global npm install.
- GT911 touch and the CH422G moved to the ESP-IDF I2C master driver. This mitigates an interrupt watchdog reboot; a long-duration recurrence test is still open.
- The application partition was uploaded while preserving the bootloader, partitions and pairing NVS. [Display rules](docs/UI_CONSISTENCY.md) · [Upload record](docs/ui-no-credit-badge-build.json)

### 2026-10-20 — Paired-phone presence · PC 0.3.0

- Added independent authenticated PC/phone links, role-specific numeric confirmation and selective bond deletion, plus the 60-second absence policy and local sensing switch.
- Removed phone advertising scans, address/alias settings and scan APIs; migrated to board-owned settings and read-only schema2 PC status while preserving valid account/display settings and bonds.
- Fixed Windows saved-peer GATT discovery using cached services and characteristics first, with bounded fresh fallback.
- Reduced font storage, refreshed five-language UI and added state/role/transport/migration checks to CI. [Build and hardware scope](docs/BLE_PRESENCE.md)


### 2026-10-16 — Recovery and connection hardening

- Hardened corrupt-settings backup and defaults recovery, saved BLE peer reconnects and scan reset, malformed control JSON handling, revision checks, NVS write intervals, Orca path checks and 32MiB PSRAM reporting. The Python companion's USB UART is experimental and transmission-only; receiver firmware is unimplemented and device delivery is unconfirmed.

### 2026-10-16 — Languages and scheduled screen-off

- Added Korean, Simplified Chinese, Japanese, English and German selection, synchronized between the web UI and ESP32.
- Added a daily backlight-off schedule, overnight ranges and five-minute touch wake. BLE and incoming data remain active.
- Added a direct time-entry keypad and fixed device settings saves rebooting the ESP32 and reverting preferences.
- Added a shared translation catalog, complete UI glyph subsets and settings, time-boundary and rendering checks. [Usage and verification](docs/LANGUAGES_AND_SCREEN_SCHEDULE.md)

### 2026-10-16 — Pixel character animation

- **Periodic screen-shift fix:** Replaced CPU sampling's full task/stack scan with two idle-counter reads, and moved heap queries and BLE transmission outside the UI lock. Animations and five-second diagnostics remain enabled. Added a regression test using the firmware sampler itself. [Analysis and verification](docs/RUNTIME_METRICS.md)
- **Hardware resource measurements:** Home averages 6.10% CPU and 7.43fps; detail averages 6.08% and 2.57fps; free PSRAM is about 891KiB. Added five-second diagnostics, a numeric-only collector and tests for field filtering and unchanged dashboard cadence. [Measurement record](docs/RUNTIME_METRICS.md)
- Home cards and account details now breathe, blink, change expression and make occasional small gestures according to quota/source state, with separate timing for each account.
- Restored 24 original F108pro expression frames; Copilot uses native LVGL eyelids. One reusable timer updates visible characters only.
- Lossless palette storage and one shared decode buffer reduce asset storage by about 39%. CI now checks animation regressions and the PSRAM XIP/framebuffer budget alongside flash capacity.
- [Actual LVGL-rendered GIF](visuals/native/character-animation.gif) · [Implementation, resources and verification](docs/CHARACTER_ANIMATION.md). Flashed and verified the application while preserving the bootloader, partitions and pairing NVS. The user confirmed the physical display reconnected over BLE and operates normally.

### 2026-10-15 — Stable account quotas and scheduled web updates

- **Fixed quota ownership during account switches:** Codex and Claude usage follows the actual active account. Saved account IDs, order and aliases stay in place, and different members of the same organization remain separate.
- **Last confirmed readings and plans:** Only readings belonging to the same account are retained in memory. An inactive default account starts as unknown after an app restart if no reading is available. The saved “plan unknown” placeholder is cleared while user-defined plans are preserved.
- **Removed two-second web polling:** The dashboard refreshes once **two seconds before the next scheduled transfer**—58 seconds after the previous ACK with a 60-second interval. Interval changes reschedule the update. Source cache changes wait for the regular transfer; pairing, connection status and user actions remain immediate.
- **Verification and rollout:** All 35 tests and browser checks with simulated source/BLE passed. Applied to the existing installation while preserving account settings, startup registration and runtime binaries. Physical LCD behavior during actual account switches was not directly verified for this change. [Verification record](docs/VERIFICATION.md) · [Implementation commit](https://github.com/guyster323/ESP32_7inch_Quotamon/commit/4c0c839e85358287c8bb7f744e5df3814eeab969)

## Build and documentation

| Get started | Understand the system | Inspect the evidence |
|---|---|---|
| [Portable setup and recovery](docs/PORTABLE_BRIDGE.md) | [Architecture](docs/ARCHITECTURE.md) | [Verification](docs/VERIFICATION.md) |
| [Firmware and BOOT/RESET](docs/UPLOAD.md) | [BLE protocol](docs/BLE_PROTOCOL.md) | [Source research](docs/RESEARCH.md) |

<details>
<summary>Local builds and motion asset generation</summary>

The native preview uses Visual Studio C++/CMake on Windows. Generated sprites and Korean fonts are committed.

```powershell
python tools/bootstrap_dependencies.py
npm ci --prefix orca-integration
npm test --prefix orca-integration

tools\build_native.cmd
build\native\quotamon_protocol_test.exe
python tools/verify_native_visuals.py
python tools/verify_character_animation.py
build\native\espmonitor_sim.exe
```

The README GIF and still image use **Pillow and the native simulator**, with the local Noto Sans KR font or Windows Segoe UI.

```powershell
python -m pip install Pillow==12.3.0 imageio-ffmpeg==0.6.0 fonttools playwright==1.63.0
python -m playwright install chromium
python tools/generate_readme_media.py
```

Run `python tools/generate_readme_media.py` to regenerate the PNG, GIF and H.264 MP4 files. Open `assets/readme/index.html` locally to switch between all 16 languages.

The generator never reads running Orca or account data. Assets are written to `assets/readme/`, with generation metadata in `assets/readme/media.json`.

| Path | Purpose |
|---|---|
| `firmware/` | Waveshare RGB/GT911 port + ESP-IDF NimBLE receiver |
| `native/` | Shared LVGL UI, fonts, sprites and Windows simulator |
| `portable/` | Windows tray launcher and local settings UI |
| `orca-integration/` | Unmodified Orca access, shared bridge core and BLE control |
| `protocol/` | BLE frame decoder |
| `assets/` · `visuals/` | Pixel companions, motion graphics and native screen examples |

The older [internal Orca integration patch](docs/ORCA_INTEGRATION.md) remains optional developer reference material. The portable flow does not require it.

</details>

## Credits

Inspired by the pixel artwork and split percentage bars of [F108pro Usage Monitor](https://github.com/guyster323/F108pro_Usage_monitor). Codex/Cursor/Claude/Grok use its MIT assets. The lavender Copilot pilot robot is original, unofficial artwork created for this project.

[Orca](https://github.com/stablyai/orca) · [Waveshare LCD-7](https://docs.waveshare.com/ESP32-S3-Touch-LCD-7/Instructions-For-Use) · [LVGL](https://github.com/lvgl/lvgl) · [ESP-IDF](https://github.com/espressif/esp-idf) · [Noto Sans KR](https://github.com/google/fonts/tree/main/ofl/notosanskr)

Project code: [MIT](LICENSE). Artwork, fonts, ports and runtime dependencies retain their respective [third-party notices](THIRD_PARTY_NOTICES.md).
