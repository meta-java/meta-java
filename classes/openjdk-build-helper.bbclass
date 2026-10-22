# OpenJDK's makefiles get the number of jobs via configure (--with-jobs, see
# below) and must not be passed ${PARALLEL_MAKE} on top of that.
EXTRA_OEMAKE:remove:task-compile = "${PARALLEL_MAKE}"
EXTRA_OEMAKE:remove:task-install = "${PARALLEL_MAKEINST}"

# OpenJDK supports parallel compilation but uses a plain number for this.
# In OE we have PARALLEL_MAKE which is the actual option passed to make,
# e.g. "-j 4".
def openjdk_build_helper_get_parallel_make(d):
    pm = d.getVar('PARALLEL_MAKE');
    if not pm or '-j' not in pm:
        return 1

    return pm.partition('-j')[2].strip().split(' ')[0]

# OpenJDK uses slightly different names for certain arches. We need to know
# this to create some files which are expected by the build.
def openjdk_build_helper_get_jdk_arch(d):
    import bb

    jdk_arch = d.getVar('TRANSLATED_TARGET_ARCH')
    if jdk_arch == "x86-64":
        jdk_arch = "amd64"
    elif jdk_arch == "powerpc":
        jdk_arch = "ppc"
    elif jdk_arch == "powerpc64":
        jdk_arch = "ppc64"
    elif jdk_arch in ['i486', 'i586', 'i686']:
        jdk_arch = "i386"

    return jdk_arch

# Shark also needs slightly different names for certain arches. Due to the fact
# these differ from the "normal" OpenJDK arch names we have a separate function
# for Shark here. Furthermore we warn if we think Shark doesn't support the arch
def openjdk_build_helper_get_llvm_configure_arch(d):
    import bb;

    arch = d.getVar('TRANSLATED_TARGET_ARCH')
    if arch in ['i386', 'i486', 'i586', 'i686', 'x86-64']:
        arch = "x86"
    elif arch in ['mipsel', 'mips']:
        arch = "mips"
    elif arch in ['powerpc', 'powerpc64']:
        arch = "powerpc"
    elif arch == "arm":
        arch = "arm"
    else:
        if bb.utils.contains('PACKAGECONFIG', 'shark', True, False, d):
            bb.warn("%s does not support %s in Shark builds yet" % (d.getVar('PN'), arch) );

    return arch
