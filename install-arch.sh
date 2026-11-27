#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TMP_DIR="$(mktemp -d /tmp/krestore-arch.XXXXXX)"

cleanup() {
    rm -rf "${TMP_DIR}" \
           "${ROOT_DIR}/build" \
           "${ROOT_DIR}/pkg" \
           "${ROOT_DIR}/src/build" \
           "${ROOT_DIR}"/krestore-*.pkg.tar.zst
}
trap cleanup EXIT

mkdir -p "${TMP_DIR}/build" "${TMP_DIR}/pkg"

cd "${ROOT_DIR}"

echo "==> Construyendo paquete de Arch Linux para KRestore..."
BUILDDIR="${TMP_DIR}/build" PKGDEST="${TMP_DIR}/pkg" makepkg -f -c

PKG_FILE="$(ls -t "${TMP_DIR}/pkg"/krestore-*.pkg.tar.zst 2>/dev/null | grep -v -- '-debug-' | head -n 1 || true)"
if [[ -z "${PKG_FILE}" ]]; then
    echo "Error: no se encontró el paquete generado (.pkg.tar.zst)." >&2
    exit 1
fi

echo "==> Paquete generado: $(basename "${PKG_FILE}")"
echo "==> Instalando en el sistema con pacman (requiere sudo)..."
sudo pacman -U --noconfirm "${PKG_FILE}"

# Limpiar instalación local previa en ~/.local si existiera para evitar duplicados
rm -f "${HOME}/.local/bin/krestore" \
      "${HOME}/.local/share/applications/org.kde.krestore.desktop"

if command -v kbuildsycoca6 >/dev/null 2>&1; then
    kbuildsycoca6 --noincremental >/dev/null 2>&1 || true
fi

echo "✔ KRestore instalado correctamente en /usr/bin/krestore (archivos temporales limpiados)"
