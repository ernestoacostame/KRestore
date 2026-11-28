# KRestore

**[English](#english)** | **[Español](#espa%C3%B1ol)**

---

## English

**KRestore** is a native **KDE Plasma 6** application (built with C++20, Qt 6, Kirigami, and KDE Frameworks 6) organized into three sidebar sections (**Global**, **Wallpapers**, and **Layout**) to snapshot and restore your Plasma desktop configuration, manage wallpapers across monitors and screens, and switch desktop panel layouts with a single **Apply** click.

### Sections & Features

#### 1. Global (Desktop Snapshots)
- **Visual Snapshot Grid (Global Theme style)**: Displays your saved snapshots as 16:10 preview cards with a desktop screenshot, active badge, creation date, size, and an **Apply** button, alongside a **+ New Snapshot** tile directly in the grid.
- **Automatic Desktop Previews**: Uses `spectacle` (`-b -n -m`) to capture the current monitor when creating a snapshot (falling back to the current wallpaper if needed). You can also retake the screenshot or choose a custom preview image at any time.
- **Complete Plasma Configuration Backup**:
  - **Config files (`~/.config/`)**: `kdeglobals`, `plasmarc`, `plasmashellrc`, `plasma-org.kde.plasma.desktop-appletsrc` (panels, widgets, desktop layout, wallpapers), `kwinrc`, `kwinrulesrc`, `kwinoutputconfig.json`, `kcminputrc` (cursor theme & size), `ksplashrc`, `kscreenlockerrc`, `kglobalshortcutsrc`, `plasmanotifyrc`, `plasma-localerc`, `breezerc`, `klassyrc`, `lightlyrc`, `Trolltech.conf`, `kded6rc`, `kded5rc`, `gtkrc`, `gtkrc-2.0`, `xsettingsd/xsettingsd.conf`, plus `gtk-3.0/`, `gtk-4.0/`, `Kvantum/`, and any additional `plasma*` / `kwin*` config files (excluding `plasma-nm` and `.lock` files).
  - **Referenced Wallpapers**: Automatically backs up custom wallpaper files referenced in `plasma-org.kde.plasma.desktop-appletsrc` and `kscreenlockerrc` so missing wallpapers are restored when needed.
  - **Optional Local Assets (`~/.local/share/`)**:
    - Themes & styles: `color-schemes`, `plasma/desktoptheme`, `plasma/look-and-feel`, `plasma/plasmoids`, `plasma/layout-templates`, `aurorae`, `kwin`, and `wallpapers`.
    - Local icon packs: `icons` (optional, to keep snapshots lightweight when icon packs remain installed).
- **Run External Customization Scripts**: Built-in runner with live console output and an option to automatically create a safety backup snapshot before executing any installer or script.
- **Manual Plasma Reload**: Quick toolbar action to reload Plasma and KWin at any time.

#### 2. Wallpapers
- **Wallpaper Grid + New Wallpaper Tile**: Scans `/usr/share/wallpapers` and `~/.local/share/wallpapers`, with a **+ New Wallpaper** tile to import local images (`png`, `jpg`, `jpeg`, `webp`, `avif`, `heic`).
- **Monitor Selection**: Apply to **All monitors** or target a specific connected monitor (`DP-1`, `HDMI-1`, etc.).
- **Multi-Target Application**: Choose independently whether to apply the wallpaper to:
  - **Desktop** (via `org.kde.PlasmaShell /PlasmaShell evaluateScript`)
  - **Lock Screen** (`~/.config/kscreenlockerrc`)
  - **Login Screen** (`/etc/plasmalogin.conf` for Plasma Login Manager, using `pkexec` to copy the image to `/usr/share/wallpapers/` and update the greeter config)

#### 3. Layout
Switch between ready-to-use Plasma panel layouts via `org.kde.PlasmaShell /PlasmaShell evaluateScript`, with an option to automatically create a safety snapshot before switching:
- **macOS Style**: Top panel (`kicker`, `appmenu`, `panelspacer`, `systemtray`, `digitalclock`) + centered floating bottom dock (`icontasks`).
- **Windows 11 Style**: Bottom panel with centered launcher (`kickoff`) and icon-only task manager (`icontasks`), plus right-aligned system tray, clock, and Show Desktop.
- **Windows 10 Style**: Classic left-aligned bottom panel (`kickoff`, `taskmanager`) with right-aligned system tray, clock, and Show Desktop.

---

### How Snapshot Restore Works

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

---

### Building & Installation

#### Dependencies
- CMake (`>= 3.20`), Extra CMake Modules (`extra-cmake-modules`), C++20 compiler
- Qt 6 (`qt6-base`, `qt6-declarative`)
- KDE Frameworks 6 (`kcoreaddons`, `ki18n`, `kconfig`, `kiconthemes`, `kirigami`, `qqc2-desktop-style`)
- `spectacle` (for automatic desktop preview screenshots)
- `polkit` (`pkexec`, for applying login screen wallpapers)

#### Arch Linux (System Package)
Use the included `PKGBUILD` and installation script to build a `.pkg.tar.zst` package and install it system-wide (`/usr/bin/krestore`), cleaning up temporary build files afterwards:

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

**KRestore** es una aplicación nativa para **KDE Plasma 6** (desarrollada en C++20, Qt 6, Kirigami y KDE Frameworks 6) organizada en tres secciones desde una barra lateral (**Global**, **Wallpapers** y **Layout**) para respaldar y restaurar tu configuración de Plasma, gestionar fondos de pantalla por monitor y pantalla, y cambiar el diseño de paneles con un clic en **Aplicar**.

### Secciones y funcionalidades

#### 1. Global (Snapshots de Plasma)
- **Cuadrícula visual de Snapshots (estilo Tema Global)**: muestra tus snapshots como tarjetas `16:10` con captura de pantalla del escritorio, etiqueta de estado activo, fecha, tamaño y botón **Aplicar**, junto a un recuadro **Nuevo Snapshot** con **`+`** en el centro.
- **Capturas de pantalla automáticas**: usa `spectacle` (`-b -n -m`) para capturar el monitor actual al crear un snapshot (con respaldo al fondo de pantalla si fuera necesario). También puedes volver a tomar la captura o elegir una imagen personalizada en cualquier momento.
- **Respaldo completo de Plasma**:
  - **Archivos de configuración (`~/.config/`)**: `kdeglobals`, `plasmarc`, `plasmashellrc`, `plasma-org.kde.plasma.desktop-appletsrc` (paneles, widgets, disposición del escritorio y fondos), `kwinrc`, `kwinrulesrc`, `kwinoutputconfig.json`, `kcminputrc` (tema y tamaño de cursores), `ksplashrc`, `kscreenlockerrc`, `kglobalshortcutsrc`, `plasmanotifyrc`, `plasma-localerc`, `breezerc`, `klassyrc`, `lightlyrc`, `Trolltech.conf`, `kded6rc`, `kded5rc`, `gtkrc`, `gtkrc-2.0`, `xsettingsd/xsettingsd.conf`, además de las carpetas `gtk-3.0/`, `gtk-4.0/`, `Kvantum/` y cualquier archivo adicional `plasma*` / `kwin*` (excluyendo `plasma-nm` y archivos `.lock`).
  - **Fondos de pantalla referenciados**: respalda automáticamente los fondos personalizados configurados en `plasma-org.kde.plasma.desktop-appletsrc` y `kscreenlockerrc` para restaurarlos si faltan en su ruta original.
  - **Recursos locales opcionales (`~/.local/share/`)**:
    - Temas y estilos: `color-schemes`, `plasma/desktoptheme`, `plasma/look-and-feel`, `plasma/plasmoids`, `plasma/layout-templates`, `aurorae`, `kwin` y `wallpapers`.
    - Paquetes de iconos locales: `icons` (opcional, para mantener snapshots ligeros cuando los iconos siguen instalados).
- **Ejecutor de scripts / personalizaciones externas**: consola integrada en vivo con opción de crear automáticamente un **snapshot de seguridad** antes de aplicar cambios.
- **Recarga manual de Plasma**: botón directo en la barra superior para recargar Plasma y KWin en cualquier momento.

#### 2. Wallpapers
- **Cuadrícula de fondos + recuadro Nuevo Wallpaper**: explora `/usr/share/wallpapers` y `~/.local/share/wallpapers`, e incluye la tarjeta **Nuevo Wallpaper** con **`+`** en el centro para importar imágenes locales (`png`, `jpg`, `jpeg`, `webp`, `avif`, `heic`).
- **Selección de monitor**: permite aplicar el fondo en **Todos los monitores** o elegir un monitor concreto (`DP-1`, `HDMI-1`, etc.).
- **Destinos configurables**: casillas independientes para aplicar el fondo en:
  - **Escritorio** (mediante `org.kde.PlasmaShell /PlasmaShell evaluateScript`)
  - **Pantalla de bloqueo** (`~/.config/kscreenlockerrc`)
  - **Pantalla de login** (`/etc/plasmalogin.conf` para Plasma Login Manager, usando `pkexec` para copiar la imagen a `/usr/share/wallpapers/` y actualizar el greeter)

#### 3. Layout
Permite cambiar la disposición de paneles mediante `org.kde.PlasmaShell /PlasmaShell evaluateScript`, con opción de crear un **snapshot de respaldo automático** antes de aplicar el cambio:
- **Estilo macOS**: panel superior (`kicker`, `appmenu`, `panelspacer`, `systemtray`, `digitalclock`) + dock inferior flotante centrado con gestor de tareas solo iconos (`icontasks`).
- **Estilo Windows 11**: panel inferior con lanzador (`kickoff`) y gestor de tareas solo iconos (`icontasks`) centrados, más bandeja del sistema, reloj y mostrar escritorio a la derecha.
- **Estilo Windows 10**: panel inferior clásico alineado a la izquierda (`kickoff`, `taskmanager`) con bandeja del sistema, reloj y mostrar escritorio a la derecha.

---

### Cómo funciona la restauración de Snapshots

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

---

### Compilación e instalación

#### Dependencias
- CMake (`>= 3.20`), Extra CMake Modules (`extra-cmake-modules`), compilador C++20
- Qt 6 (`qt6-base`, `qt6-declarative`)
- KDE Frameworks 6 (`kcoreaddons`, `ki18n`, `kconfig`, `kiconthemes`, `kirigami`, `qqc2-desktop-style`)
- `spectacle` (para las capturas automáticas de vista previa)
- `polkit` (`pkexec`, para cambiar el fondo de la pantalla de login)

#### Arch Linux (paquete del sistema)
Usa el `PKGBUILD` y el script incluidos para generar el paquete `.pkg.tar.zst`, instalarlo en `/usr/bin/krestore` y limpiar los archivos temporales al terminar:

```bash
./install-arch.sh
```

#### Compilación manual con CMake (instalación de usuario)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build -j"$(nproc)"
cmake --install build
```
