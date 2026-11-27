# KRestore

*Read this in other languages: [Español](README.es.md)*

**KRestore** is a native **KDE Plasma 6** application (built with C++20, Qt 6, Kirigami, and KDE Frameworks 6) to create visual snapshots of your Plasma desktop configuration, apply external customization scripts or themes safely, and switch between saved snapshots with a single **Apply** click.

---

## Features

- **Visual Snapshot Grid (Global Theme style)**: Displays your saved snapshots as 16:10 preview cards with a desktop screenshot, active badge, creation date, size, and an **Apply** button.
- **Automatic Desktop Previews**: Uses `spectacle` (`-b -n -m`) to capture the current monitor when creating a snapshot (falling back to the current wallpaper if needed). You can also retake the screenshot or choose a custom preview image at any time.
- **Complete Plasma Configuration Backup**:
  - **Config files (`~/.config/`)**: `kdeglobals`, `plasmarc`, `plasmashellrc`, `plasma-org.kde.plasma.desktop-appletsrc` (panels, widgets, desktop layout, wallpapers), `kwinrc`, `kwinrulesrc`, `kwinoutputconfig.json`, `kcminputrc` (cursor theme & size), `ksplashrc`, `kscreenlockerrc`, `kglobalshortcutsrc`, `plasmanotifyrc`, `plasma-localerc`, `breezerc`, `klassyrc`, `lightlyrc`, `Trolltech.conf`, `kded6rc`, `kded5rc`, `gtkrc`, `gtkrc-2.0`, `xsettingsd/xsettingsd.conf`, plus `gtk-3.0/`, `gtk-4.0/`, `Kvantum/`, and any additional `plasma*` / `kwin*` config files (excluding `plasma-nm` and `.lock` files).
  - **Referenced Wallpapers**: Automatically backs up custom wallpaper files referenced in `plasma-org.kde.plasma.desktop-appletsrc` and `kscreenlockerrc` so missing wallpapers are restored when needed.
  - **Optional Local Assets (`~/.local/share/`)**:
    - Themes & styles: `color-schemes`, `plasma/desktoptheme`, `plasma/look-and-feel`, `plasma/plasmoids`, `plasma/layout-templates`, `aurorae`, `kwin`, and `wallpapers`.
    - Local icon packs: `icons` (optional, to keep snapshots lightweight when icon packs remain installed).
- **Run External Customization Scripts**: Built-in runner with live console output and an option to automatically create a safety backup snapshot before executing any installer or script.
- **Manual Plasma Reload**: Quick toolbar action to reload Plasma and KWin at any time.

---

## How It Works

### 1. Creating a Snapshot
Snapshots are stored in `~/.local/share/krestore/snapshots/<id>/`:
- `config/` holds the captured configuration files and directories (`gtk-3.0`, `gtk-4.0`, `Kvantum`).
- `local_share/` holds the optional local themes, icons, and referenced wallpapers (`wallpapers_map.json`).
- `preview.png` stores the desktop preview image (scaled to max 960 px wide).
- `metadata.json` stores the snapshot name, description, timestamp, size, and an extracted summary (Plasma theme, color scheme, icon theme, cursor theme & size, window decoration, wallpaper, panel count, and Look & Feel package).

### 2. Applying / Restoring a Snapshot
When you click **Apply** (or double-click a snapshot thumbnail), KRestore performs a clean restore in the background:
1. **Stops `plasmashell`** (`systemctl --user stop plasma-plasmashell.service`, or `kquitapp6 plasmashell` as fallback) *before* touching config files, preventing `plasmashell` from overwriting `plasma-org.kde.plasma.desktop-appletsrc` on exit.
2. **Cleans leftover customization files**:
   - Removes optional config files (`breezerc`, `klassyrc`, `lightlyrc`, `kwinrulesrc`, `ksplashrc`, `gtkrc`, `gtkrc-2.0`, `xsettingsd/xsettingsd.conf`) from `~/.config/` if they did not exist in the target snapshot.
   - Replaces `gtk-3.0/`, `gtk-4.0/`, and `Kvantum/` cleanly.
   - Replaces tracked `~/.local/share/` theme directories when the snapshot includes local themes.
3. **Restores all snapshot files** into `~/.config/` and `~/.local/share/`.
4. **Forces live KDE/KWin reload**:
   - Runs `kbuildsycoca6`.
   - Clears cached keys (`ColorScheme`, `ColorSchemeHash`, `name`, `cursorTheme`) momentarily so `plasma-apply-colorscheme`, `plasma-apply-desktoptheme`, and `plasma-apply-cursortheme` always apply the restored settings live to `kwin_wayland` and running apps instead of skipping them.
   - Calls `org.kde.KWin /KWin reconfigure` and `org.kde.kded6 /kded reconfigure` over D-Bus, and emits `org.kde.KGlobalSettings.notifyChange` signals.
5. **Starts `plasmashell`** (`systemctl --user start plasma-plasmashell.service`, or `plasmashell` detached).

---

## Building & Installation

### Dependencies
- CMake (`>= 3.20`), Extra CMake Modules (`extra-cmake-modules`), C++20 compiler
- Qt 6 (`qt6-base`, `qt6-declarative`)
- KDE Frameworks 6 (`kcoreaddons`, `ki18n`, `kconfig`, `kiconthemes`, `kirigami`, `qqc2-desktop-style`)
- `spectacle` (for automatic desktop preview screenshots)

### Arch Linux (System Package)
Use the included `PKGBUILD` and installation script to build a `.pkg.tar.zst` package and install it system-wide (`/usr/bin/krestore`):

```bash
./install-arch.sh
```

### Manual CMake Build (User Prefix)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build -j"$(nproc)"
cmake --install build
```
