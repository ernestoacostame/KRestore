# KRestore

**[English](#english)** | **[Español](#espa%C3%B1ol)**

---

## English

**KRestore** is a native **KDE Plasma 6** application (built with C++20, Qt 6, Kirigami, and KDE Frameworks 6) to create visual snapshots of your Plasma desktop configuration, apply external customization scripts or themes safely, and switch between saved snapshots with a single **Apply** click.

### Features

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

### How It Works

#### 1. Creating a Snapshot
Snapshots are stored in `~/.local/share/krestore/snapshots/<id>/`:
- `config/` holds the captured configuration files and directories (`gtk-3.0`, `gtk-4.0`, `Kvantum`).
- `local_share/` holds the optional local themes, icons, and referenced wallpapers (`wallpapers_map.json`).
- `preview.png` stores the desktop preview image (scaled to max 960 px wide).
- `metadata.json` stores the snapshot name, description, timestamp, size, and an extracted summary (Plasma theme, color scheme, icon theme, cursor theme & size, window decoration, wallpaper, panel count, and Look & Feel package).

#### 2. Applying / Restoring a Snapshot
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

### Building & Installation

#### Dependencies
- CMake (`>= 3.20`), Extra CMake Modules (`extra-cmake-modules`), C++20 compiler
- Qt 6 (`qt6-base`, `qt6-declarative`)
- KDE Frameworks 6 (`kcoreaddons`, `ki18n`, `kconfig`, `kiconthemes`, `kirigami`, `qqc2-desktop-style`)
- `spectacle` (for automatic desktop preview screenshots)

#### Arch Linux (System Package)
Use the included `PKGBUILD` and installation script to build a `.pkg.tar.zst` package and install it system-wide (`/usr/bin/krestore`):

```bash
./install-arch.sh
```

#### Manual CMake Build (User Prefix)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build -j"$(nproc)"
cmake --install build
```

---

## Español

**KRestore** es una aplicación nativa para **KDE Plasma 6** (desarrollada en C++20, Qt 6, Kirigami y KDE Frameworks 6) diseñada para crear snapshots visuales de tu configuración de Plasma, aplicar scripts o temas externos de forma segura y cambiar entre configuraciones guardadas con un solo clic en **Aplicar**.

### Qué hace

- **Cuadrícula visual de Snapshots (estilo Tema Global)**: muestra tus snapshots como tarjetas `16:10` con una captura de pantalla del escritorio, etiqueta de estado activo, fecha de creación, tamaño y botón **Aplicar**.
- **Capturas de pantalla automáticas**: usa `spectacle` (`-b -n -m`) para capturar el monitor actual al crear un snapshot (con respaldo al fondo de pantalla si fuera necesario). También puedes volver a tomar la captura o elegir una imagen personalizada en cualquier momento.
- **Respaldo completo de Plasma**:
  - **Archivos de configuración (`~/.config/`)**: `kdeglobals`, `plasmarc`, `plasmashellrc`, `plasma-org.kde.plasma.desktop-appletsrc` (paneles, widgets, disposición del escritorio y fondos), `kwinrc`, `kwinrulesrc`, `kwinoutputconfig.json`, `kcminputrc` (tema y tamaño de cursores), `ksplashrc`, `kscreenlockerrc`, `kglobalshortcutsrc`, `plasmanotifyrc`, `plasma-localerc`, `breezerc`, `klassyrc`, `lightlyrc`, `Trolltech.conf`, `kded6rc`, `kded5rc`, `gtkrc`, `gtkrc-2.0`, `xsettingsd/xsettingsd.conf`, además de las carpetas `gtk-3.0/`, `gtk-4.0/`, `Kvantum/` y cualquier archivo adicional `plasma*` / `kwin*` (excluyendo `plasma-nm` y archivos `.lock`).
  - **Fondos de pantalla referenciados**: respalda automáticamente los fondos personalizados configurados en `plasma-org.kde.plasma.desktop-appletsrc` y `kscreenlockerrc` para restaurarlos si faltan en su ruta original.
  - **Recursos locales opcionales (`~/.local/share/`)**:
    - Temas y estilos: `color-schemes`, `plasma/desktoptheme`, `plasma/look-and-feel`, `plasma/plasmoids`, `plasma/layout-templates`, `aurorae`, `kwin` y `wallpapers`.
    - Paquetes de iconos locales: `icons` (opcional, para mantener snapshots ligeros cuando los iconos siguen instalados).
- **Ejecutor de scripts / personalizaciones externas**: permite ejecutar instaladores o scripts desde una consola integrada en vivo, con la opción de crear automáticamente un **snapshot de seguridad** antes de aplicar cambios.
- **Recarga manual de Plasma**: botón directo en la barra superior para recargar Plasma y KWin en cualquier momento.

### Cómo funciona

#### 1. Creación de un Snapshot
Cada snapshot se guarda en `~/.local/share/krestore/snapshots/<id>/`:
- `config/` contiene los archivos y carpetas de configuración capturados (`gtk-3.0`, `gtk-4.0`, `Kvantum`).
- `local_share/` contiene los temas, iconos y fondos referenciados (`wallpapers_map.json`).
- `preview.png` guarda la vista previa del escritorio (escalada a un máximo de 960 px de ancho).
- `metadata.json` almacena el nombre, descripción, fecha, tamaño y un resumen extraído automáticamente (tema de Plasma, esquema de colores, iconos, cursores, decoración de ventanas, fondo de pantalla, número de paneles y Look & Feel).

#### 2. Aplicación / Restauración de un Snapshot
Al pulsar **Aplicar** (o hacer doble clic en la miniatura), KRestore ejecuta una restauración limpia en segundo plano:
1. **Detiene `plasmashell`** (`systemctl --user stop plasma-plasmashell.service`, o `kquitapp6 plasmashell` como respaldo) *antes* de sobrescribir los archivos, evitando que `plasmashell` vuelva a escribir su estado en memoria al cerrarse.
2. **Limpia archivos residuales de personalizaciones anteriores**:
   - Elimina archivos opcionales (`breezerc`, `klassyrc`, `lightlyrc`, `kwinrulesrc`, `ksplashrc`, `gtkrc`, `gtkrc-2.0`, `xsettingsd/xsettingsd.conf`) de `~/.config/` si no existían en el snapshot que estás restaurando.
   - Reemplaza limpiamente las carpetas `gtk-3.0/`, `gtk-4.0/` y `Kvantum/`.
   - Limpia y reemplaza las carpetas de temas en `~/.local/share/` cuando el snapshot incluye temas locales.
3. **Copia los archivos del snapshot** a `~/.config/` y `~/.local/share/`.
4. **Fuerza la recarga en vivo de KDE/KWin**:
   - Ejecuta `kbuildsycoca6`.
   - Limpia momentáneamente las claves cacheadas (`ColorScheme`, `ColorSchemeHash`, `name`, `cursorTheme`) para que `plasma-apply-colorscheme`, `plasma-apply-desktoptheme` y `plasma-apply-cursortheme` apliquen siempre los cambios en vivo sobre `kwin_wayland` y las aplicaciones abiertas sin omitirlos.
   - Invoca `org.kde.KWin /KWin reconfigure` y `org.kde.kded6 /kded reconfigure` por D-Bus y emite señales `org.kde.KGlobalSettings.notifyChange`.
5. **Inicia `plasmashell`** (`systemctl --user start plasma-plasmashell.service`, o `plasmashell` en segundo plano).

### Compilación e instalación

#### Dependencias
- CMake (`>= 3.20`), Extra CMake Modules (`extra-cmake-modules`), compilador C++20
- Qt 6 (`qt6-base`, `qt6-declarative`)
- KDE Frameworks 6 (`kcoreaddons`, `ki18n`, `kconfig`, `kiconthemes`, `kirigami`, `qqc2-desktop-style`)
- `spectacle` (para las capturas automáticas de vista previa)

#### Arch Linux (paquete del sistema)
Usa el `PKGBUILD` y el script incluidos para generar el paquete `.pkg.tar.zst` e instalarlo en `/usr/bin/krestore`:

```bash
./install-arch.sh
```

#### Compilación manual con CMake (instalación de usuario)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build -j"$(nproc)"
cmake --install build
```
