
PATCHES_URI = "\
    file://0001-Allow-using-a-system-installed-libjpeg.patch \
    file://0002-Allow-using-a-system-installed-libpng.patch \
    file://0003-build-fix-build-on-as-needed-toolchains-generic.patch \
    file://0004-don-t-expect-fqpn-for-make.patch \
    file://0005-autoconf-filter-aclocal-copy-too.patch \
    file://0006-autoconf-handle-extra-output.patch \
    file://0007-fix-assembler-flag-handling-in-makefile.patch \
    file://0008-autoconf-fix-shark-build-common.patch \
    file://0010-autoconf-remove-shell-variables-from-autoheader.patch \
    file://0013-autoconf-remove-Werror.patch \
    ${HOTSPOT_UB_PATCH} \
    file://2001-jdk-comparison-between-pointer-and-integer.patch \
    file://2002-jdk-Allow-using-a-system-installed-libjpeg.patch \
    file://2003-jdk-Allow-using-a-system-installed-libpng.patch \
    file://2004-jdk-use-correct-include-for-poll.patch \
    file://2005-jdk-use-correct-include-for-signal.patch \
    file://2006-jdk-disable-backtrace-musl-build-fix.patch \
    file://2007-jdk-no-genx11-in-headless.patch \
    file://2008-jdk-no-unused-deps.patch \
    file://2016-jdk-oglcontext-use-snprintf.patch \
    file://2017-jdk-filechannelimpl-enable-gnu-source.patch \
"
HOTSPOT_UB_PATCH = "\
    file://1001-hotspot-fix-crash-on-JNI_CreateJavaVM.patch \
    file://1002-hotspot-use-correct-include-for-poll.patch \
    file://1003-hotspot-don-t-rely-on-old-SysV-SIGCLD.patch \
    file://1005-hotspot-Zero-build-requires-disabled-warnings.patch \
    file://1008-hotspot-handle-format-error-for-GCC-7.patch \
    file://1012-hotspot-enable-Wno-error.patch \
    file://1014-hotspot-add-lgcc-to-linux-gcc-linker-flags.patch \
    file://1015-hotspot-adlc-disable-static-libstdcxx.patch \
"
HOTSPOT_UB_PATCH:append:class-target = "\
    file://1009-hotspot-fix-adlc-flags.patch \
    file://1010-hotspot-fix-shark-build-common.patch \
    file://1011-hotspot-restrict-to-staging-dir.patch \
"

PATCHES_URI:append:class-target = "\
    file://1013-hotspot-add-missing-includes-for-shark-build-pt2.patch \
"

PATCHES_URI:append:libc-musl = "\
    ${OBSOLETE_ISNANF_PATCH} \
    file://musl-0003-jdk-fix-libjvm-load-on-musl-set-LD_LIBRARY_PATH.patch \
    file://musl-0005-hotspot-disable-agent-build-common.patch \
    ${DISABLE_AGENT_BUILD_PT2} \
    file://musl-0006-hotspot-os_linux-remove-glibc-dependencies-common.patch \
    ${REMOVE_GLIBC_DEPENDENCIES_PT2} \
    file://musl-0007-hotspot-os_linux_x86-remove-glibc-dependencies-fpu_c.patch \
    file://musl-0008-jdk-musl-build-fix-use-SIGRTMAX-rather-than-__SIGRTM.patch \
    file://musl-0009-jdk-musl-has-gethostby_r.patch \
    file://musl-0010-jdk-use-isnan-instead-of-isnanf.patch \
"
OBSOLETE_ISNANF_PATCH = "file://musl-0001-hotspot-stop-using-obsolete-isnanf.patch"
OBSOLETE_ISNANF_PATCH:armv7a = ""
OBSOLETE_ISNANF_PATCH:armv7ve = ""
DISABLE_AGENT_BUILD_PT2 = "file://musl-0005-hotspot-disable-agent-build-pt2.patch"
DISABLE_AGENT_BUILD_PT2:armv7a = "file://musl-0005-hotspot-disable-agent-build-pt2-aarch32.patch"
DISABLE_AGENT_BUILD_PT2:armv7ve = "file://musl-0005-hotspot-disable-agent-build-pt2-aarch32.patch"
REMOVE_GLIBC_DEPENDENCIES_PT2 = "file://musl-0006-hotspot-os_linux-remove-glibc-dependencies-pt2.patch"
REMOVE_GLIBC_DEPENDENCIES_PT2:armv7a = "file://musl-0006-hotspot-os_linux-remove-glibc-dependencies-pt2-aarch.patch"
REMOVE_GLIBC_DEPENDENCIES_PT2:armv7ve = "file://musl-0006-hotspot-os_linux-remove-glibc-dependencies-pt2-aarch.patch"

PATCHES_URI:append:libc-musl:armv7a = " file://1202-hotspot-aarch32-remaining-musl-fixes.patch"
PATCHES_URI:append:libc-musl:armv7ve = " file://1202-hotspot-aarch32-remaining-musl-fixes.patch"
PATCHES_URI:append:libc-musl:aarch64 = " file://1402-hotspot-aarch64-remaining-musl-fixes.patch"

# Force arm mode for now
ARM_INSTRUCTION_SET:armv4t = "ARM"

# Enable zero mode for arm based builds, as normal hotspot fails to build
PACKAGECONFIG:append:armv4 = " zero"
PACKAGECONFIG:append:armv5 = " zero"
PACKAGECONFIG:append:armv6 = " zero"

# Sources come from the OpenJDK GitHub mirrors; the old hg.openjdk.org
# archive URLs are gone. The aarch32 port lives in its own repository.
OPENJDK_REPO ?= "jdk8u"
OPENJDK_BRANCH ?= "master"
OPENJDK_TAG ?= "jdk8u${PV}-ga"
# The -ga tag points at the same commit as this build tag; used for the
# version string reported by java -version.
OPENJDK_BUILD_NUMBER = "b01"
# scarthgap's git fetcher treats tag= as a revision that conflicts with
# SRCREV, so pin by SRCREV only; OPENJDK_TAG names the tag SRCREV points at.
# scarthgap unpacks git sources to git/ unless destsuffix is set.
OPENJDK_URI = "git://github.com/openjdk/${OPENJDK_REPO}.git;protocol=https;branch=${OPENJDK_BRANCH};destsuffix=${BP}"
