# Emoxidize

**Emoxidize — Blood rewrite of the clean-room Emojify emoji picker, specified in `SPEC.md`. Flatpak app ID `io.github.hakergeniusz.Emoxidize-blood`. The Blood implementation is the maintained replacement for the archived MIT-licensed Rust original; the Blood fork is licensed under MITNC-1.0.**

Emoxidize is a single-instance GTK4/libadwaita emoji picker. The original app was
written in Rust; the beta Blood fork under `blood/` is written in Blood 0.0.26
using `blood-gtk` and implements the behaviour documented in [SPEC.md](SPEC.md)
(§3–§11), including the GNOME Shell paste bridge.

![icon](blood/data/icons/hicolor/128x128/apps/io.github.hakergeniusz.Emoxidize-blood.png)

## Features

- **Picker window** (default 333×400 at 5 columns; width ≈ 60·columns + 33):
  top bar with live search entry (“Search emojis...”, built-in clear button)
  and a right-side hamburger menu next to the close button (Settings, Theme
  with System/Light/Dark, and About Emoxidize using the native GNOME about
  window); scrollable emoji grid with an accent-coloured
  focus ring; bottom category bar with ten tabs — 🕘 Recents, 😀 Smileys,
  ✋ People, 🐶 Animals, 🍎 Food, ✈️ Travel, ⚽ Activities, 💡 Objects,
  ❤️ Symbols, 🏁 Flags — the active tab highlighted with an accent pill.
- **Startup state**: opens on Recents when history is non-empty, otherwise on
  Smileys; first cell focused; type-to-search works immediately without
  clicking.
- **Search**: live filter across all categories by CLDR name and keywords
  (e.g. “fire” → 🔥, firefighters, 🚒, 🎆, 🧨, 🧯, ❤️‍🔥 …); first result
  focused, `Return` activates it; no results = empty grid; the clear button
  restores the previously shown category while the category pill stays
  untouched during a search.
- **Keyboard**: letters/digits go to search, arrows move the cell focus,
  `Return` activates, `Escape` dismisses, mouse wheel scrolls.
- **Skin tones**: the setting applies the chosen tone to tone-capable emojis —
  and the **“all”** option displays every tone variant of each emoji at once,
  in both the category grid and search results.
- **GSettings** schema `io.github.hakergeniusz.Emoxidize`:
  `run-in-background`, `columns` (5–15, default 5), `skin-tone` enum
  (default/light/medium-light/medium/medium-dark/dark/**all**),
  `paste-on-select`, `multi-emoji`, `timeout-ms` (0–1000), `theme` (0 system /
  1 light / 2 dark) and an internal `recents` mirror. All keys apply live
  (external writes via `gsettings set` are picked up while running).
- **Recents**: most-recent-first, de-duplicated, capped at 40 entries,
  persisted in `$XDG_DATA_HOME/emoxidize/recents.txt`.
- **Preferences window** (600×770): Extension section (paste-automatically
  toggle — sensitive once the paste bridge is installed — with an
  Installed/Not-installed badge and a “Get Extension” link), Behavior
  (multi-emoji mode, paste delay 0–1000 ms), Appearance (skin-tone dropdown
  with seven options, columns spinner), System (run in background,
  keyboard-shortcut command with copy-to-clipboard button), footer
  “Emoxidize v<version> • Blood” in the Blood fork (the original Rust build says Rust).
- **Selection**: without the bridge the emoji is copied to the CLIPBOARD and
  the picker dismisses; in multi-emoji mode selections accumulate in the
  clipboard and the picker dismisses `timeout-ms` after the last selection.
  With the **GNOME Shell paste bridge** and “Paste automatically” enabled, the
  emoji is pasted straight into the focused window instead.
- **Lifecycle**: second launches present the existing window (present, not
  toggle); `--gapplication-service` idles without a window and is activated by
  later launches; closing honours `run-in-background`.

## GNOME Shell paste bridge

`extension/emoxidize@hakergeniusz` is a GNOME Shell (45–51) extension that
owns the bus name `io.github.hakergeniusz.Emoxidize.Extension` and exposes
`Paste(s text)`. It stores the emoji in Mutter's global clipboard (so it
survives the picker exiting) and injects <kbd>Ctrl</kbd>+<kbd>V</kbd> into the
focused window via Clutter's virtual keyboard, waiting for focus to return to
a non-picker window first.

The extension is **self-hosted** — it is not published on
extensions.gnome.org. Install it one of these ways:

- **Packages**: the Arch, Debian and Fedora packages install it to
  `/usr/share/gnome-shell/extensions/` (Debian/Fedora as the
  `gnome-shell-extension-emoxidize` package).
- **User install**: run `extension/install.sh` from a source checkout or the
  release zip (copies to `~/.local/share/gnome-shell/extensions/`); remove it
  again with `extension/uninstall.sh`.
- **Manual**: copy `extension/emoxidize@hakergeniusz/` to
  `~/.local/share/gnome-shell/extensions/` (per-user) or
  `/usr/share/gnome-shell/extensions/` (system-wide).

Then enable it:

```sh
gnome-extensions enable emoxidize@hakergeniusz
# log out/in or restart the shell if it was a fresh install
```

The Flatpak build does not include the bridge — the shell extension must live
on the host, so Flatpak users should install it from a release zip or a
checkout as above.

## CLI

```
Usage: emoxidize [OPTION…]

  -h, --help                 show help (requires a display, like every
                             invocation: GTK is initialised first)
  --gapplication-service     enter service mode
```

Unknown options are reported (`Unknown option --frobnicate`) and ignored;
positional arguments are ignored. Without a display every invocation prints
`Gtk-WARNING **: Failed to open display` and exits with status 1.

## Building and running

The Blood beta fork lives in `blood/` and is built with Blood 0.0.26 and Clang
18+:

```sh
glib-compile-schemas blood/data/
cd blood
blood pkg lock
blood check
blood test --release
blood build --release emoxidize.main -o emoxidize
GSETTINGS_SCHEMA_DIR=$PWD/data ./emoxidize
```

Its Flatpak beta manifest is
`packaging/flatpak/io.github.hakergeniusz.Emoxidize-blood.json` (app ID
`io.github.hakergeniusz.Emoxidize-blood`, branch `beta`).

The original Rust implementation remains buildable with Rust (cargo), GTK4 ≥
4.12, libadwaita ≥ 1.4 development packages, and `glib-compile-schemas`:

```sh
glib-compile-schemas data/          # produces data/gschemas.compiled
cargo build
GSETTINGS_SCHEMA_DIR=$PWD/data ./target/debug/emoxidize
# or simply: GSETTINGS_SCHEMA_DIR=$PWD/data cargo run
```

## Packages

Prebuilt packages for **amd64/x86_64 and arm64/aarch64** are attached to the
[release page](https://github.com/hakergeniusz/emoxidize/releases/tag/v1.0.0-beta.1):
Debian `.deb`, Fedora `.rpm` (each with the `gnome-shell-extension-emoxidize`
bridge package), the Arch `PKGBUILD` (works on both arches) and a Flatpak
source bundle that builds on either architecture.

To build from source instead:

| Target | Location | Build |
|---|---|---|
| Arch Linux | `packaging/arch/PKGBUILD` | `cd packaging/arch && makepkg -f` |
| Debian/Ubuntu | `packaging/debian/` | copy to repo root → `dpkg-buildpackage -us -uc -b` (cross: `dpkg-buildpackage -us -uc -B -aarm64` with `libgtk-4-dev:arm64` installed) |
| Fedora/RPM | `packaging/fedora/emoxidize.spec` | `rpmbuild -ba packaging/fedora/emoxidize.spec` (cross/prebuilt: `rpmbuild -ba --with prebuilt --target aarch64`) |
| Flatpak | `packaging/flatpak/io.github.hakergeniusz.Emoxidize.json` | `packaging/flatpak/generate-sources.sh` then `flatpak-builder --force-clean build packaging/flatpak/io.github.hakergeniusz.Emoxidize.json` |

Debian builds two packages: `emoxidize` and
`gnome-shell-extension-emoxidize`. The Fedora spec likewise has the `bridge`
subpackage. The Flatpak manifest vendors cargo dependencies via
`generate-sources.sh` (needs `flatpak-cargo-generator.py`).

To install system-wide from source: copy `target/release/emoxidize` to
`/usr/bin`, the desktop/metainfo/icon files from `data/` to their usual
`/usr/share/{applications,metainfo,icons/hicolor/…}` locations, the schema
into `/usr/share/glib-2.0/schemas/` followed by
`glib-compile-schemas /usr/share/glib-2.0/schemas/`.

## Emoji data

The catalog (`src/emoji_data.rs`) is **generated** exclusively from public
Unicode data — [emoji-test.txt](https://www.unicode.org/Public/emoji/latest/emoji-test.txt)
(canonical sequences, grouping and ordering) and the CLDR English
[annotations](https://github.com/unicode-org/cldr-json) (short names and search
keywords) — via `tools/gen_emoji_data.py`. It contains 1920 canonical emojis
across the nine categories plus skin-tone variant tables for 332 bases. To
regenerate:

```sh
python3 tools/gen_emoji_data.py
```

## Localization

The UI is available in English, Polish, German, French and Spanish.
The language follows `EMOXIDIZE_LANG` (explicit override) → `LANGUAGE` →
`LC_ALL` → `LC_MESSAGES` → `LANG` (like gettext); set `EMOXIDIZE_LANG=pl` (or `de`, `fr`, `es`, `en`) to override it. Strings live
in `src/i18n.rs` — one match per language, keyed by the English source
string, with English as the fallback. A locale of C/POSIX disables translations entirely (English), matching gettext. Layout notes for translators: every
translation must keep the same `{}` placeholders in the same order as the
English source. The emoji catalog (`src/emoji_data.rs`, names and search
keywords from Unicode CLDR) is not translated.

## Repository layout

```
blood/               Blood 0.0.26 rewrite (beta fork)
  src/main.blood     direct GTK4/libadwaita UI, single-instance lifecycle, prefs
  src/logic.blood    pure picker logic: search ranking, tones, geometry
  src/store.blood    recents persistence
  src/i18n.blood     built-in en/pl/de/fr/es translations
  src/emoji_data.blood generated Unicode/CLDR catalog (1,920 emoji)
  shim/              headerless C23 GTK/GIO/CSS shim
  data/              Blood fork schema, desktop, metainfo, red icons
  pkg/               copied helper packages and lockfile
src/main.rs          original Rust CLI handling, GTK/adw init, single-instance GApplication
src/window.rs        picker window: grid, search, categories, keyboard,
                     selection pipeline, live settings
src/prefs.rs         preferences window
src/extension.rs     GNOME Shell paste-bridge client (D-Bus)
src/store.rs         recents persistence (XDG_DATA_HOME)
src/emoji_data.rs    generated Unicode/CLDR emoji catalog
data/                GSettings schema, desktop file, metainfo, icon set
extension/           GNOME Shell paste bridge (emoxidize@hakergeniusz)
packaging/           Arch PKGBUILD, Debian dir, Fedora spec, Flatpak manifest
tools/               emoji-data generator (public Unicode sources)
SPEC.md              black-box observation spec (evidence of the clean room)
```

## License

The Blood fork under `blood/` is licensed under **MITNC-1.0 (MIT + NO CLAUDE)**
— see [LICENSE](LICENSE).

The original Emoxidize code and the `blood-gtk` dependency remain under the MIT
License. Their copyright and permission notices are preserved in
[`NOTICE`](NOTICE), [`LICENSES/original-MIT.txt`](LICENSES/original-MIT.txt)
and [`LICENSES/blood-gtk-MIT.txt`](LICENSES/blood-gtk-MIT.txt). Third-party
Unicode/CLDR emoji data and GNOME Shell extension sources retain their own
notices.
