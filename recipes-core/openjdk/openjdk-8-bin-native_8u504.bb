SUMMARY = "Prebuilt OpenJDK 8 (Eclipse Temurin) used to bootstrap openjdk-8-native"
DESCRIPTION = "\
    Building OpenJDK 8 requires an existing JDK 7 or 8 as boot JDK. This \
    recipe provides an upstream Eclipse Temurin JDK 8 binary for the build \
    host. It is only used at build time and is never installed on target. \
"
HOMEPAGE = "https://adoptium.net/"
BUGTRACKER = "https://github.com/adoptium/adoptium-support/issues"
LICENSE = "GPL-2.0-only WITH Classpath-exception-2.0"
LIC_FILES_CHKSUM = "\
    file://LICENSE;md5=3e0b59f8fac05c3c03d4a26bbda13f8f \
    file://ASSEMBLY_EXCEPTION;md5=d94f7c92ff61c5d3f8e9433f76e39f74 \
    file://THIRD_PARTY_README;md5=a380725b3de3eb1cd3e9c9f0985f24fe \
"

inherit native

# Nothing is compiled, no need for a toolchain.
INHIBIT_DEFAULT_DEPS = "1"

TEMURIN_BUILD = "b01"

# Map the build host architecture to the Temurin naming.
TEMURIN_ARCH[x86_64] = "x64"
TEMURIN_ARCH[aarch64] = "aarch64"
TEMURIN_ARCH[ppc64le] = "ppc64le"
TEMURIN_ARCH = "${@d.getVarFlag('TEMURIN_ARCH', d.getVar('BUILD_ARCH')) or 'unsupported'}"

TEMURIN_TAG = "jdk${PV}-${TEMURIN_BUILD}"
TEMURIN_FILE = "OpenJDK8U-jdk_${TEMURIN_ARCH}_linux_hotspot_${PV}${TEMURIN_BUILD}.tar.gz"

SRC_URI = "https://github.com/adoptium/temurin8-binaries/releases/download/${TEMURIN_TAG}/${TEMURIN_FILE};name=${TEMURIN_ARCH}"
SRC_URI[x64.sha256sum] = "9c70e102f527ac674ac2fe9c7d47b9a04e2d19842ba5ab8e9b33f368bbadfaea"
SRC_URI[aarch64.sha256sum] = "57b7ed8af9d48542bb49ff7894448040b17bea0a48b41677d11ecaec6129768d"
SRC_URI[ppc64le.sha256sum] = "9ab4f48f91c5e140c732cef76a332989aeef9df7a19b2436de7833ef9d7d8960"

S = "${UNPACKDIR}/${TEMURIN_TAG}"

python () {
    if d.getVar('TEMURIN_ARCH') == 'unsupported':
        raise bb.parse.SkipRecipe("No Temurin JDK 8 binary available for build host architecture %s" % d.getVar('BUILD_ARCH'))
}

do_configure[noexec] = "1"
do_compile[noexec] = "1"

# Installed under its own name so it can never be confused with the
# openjdk-8-native JDK that is built from source.
OPENJDK_8_BIN_HOME = "${libdir}/jvm/${BPN}"

do_install() {
    install -d ${D}${OPENJDK_8_BIN_HOME}
    cp -R --no-dereference --preserve=mode,links ${S}/. ${D}${OPENJDK_8_BIN_HOME}/
    # Not needed to bootstrap and only bloat sstate.
    rm -rf ${D}${OPENJDK_8_BIN_HOME}/src.zip \
           ${D}${OPENJDK_8_BIN_HOME}/sample \
           ${D}${OPENJDK_8_BIN_HOME}/demo \
           ${D}${OPENJDK_8_BIN_HOME}/man
}

# Upstream binaries, already stripped.
INHIBIT_SYSROOT_STRIP = "1"
