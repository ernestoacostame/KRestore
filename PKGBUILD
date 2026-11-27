# Maintainer: elav
pkgname=krestore
pkgver=1.0.0
pkgrel=1
pkgdesc="Native KDE Plasma 6 application to snapshot, switch, and restore desktop configurations"
arch=('x86_64')
url="https://kde.org"
license=('GPL-3.0-or-later')
depends=(
    'qt6-base'
    'qt6-declarative'
    'kcoreaddons'
    'ki18n'
    'kconfig'
    'kiconthemes'
    'kirigami'
    'qqc2-desktop-style'
    'spectacle'
)
makedepends=(
    'cmake'
    'extra-cmake-modules'
)

build() {
    local _src_root
    _src_root="$(cd "${startdir}" && pwd)"

    cmake -B "${srcdir}/build" -S "${_src_root}" \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr \
        -Wno-dev
    cmake --build "${srcdir}/build" -j"$(nproc)"
}

package() {
    DESTDIR="${pkgdir}" cmake --install "${srcdir}/build"
}
