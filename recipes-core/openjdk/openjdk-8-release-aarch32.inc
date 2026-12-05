require openjdk-8-release-common.inc

COMPATIBLE_HOST = "^$"
COMPATIBLE_HOST:armv7a = "arm"
COMPATIBLE_HOST:armv7ve = "arm"

OPENJDK_REPO = "aarch32-port-jdk8u"
OPENJDK_BRANCH = "openjdk8u${PV}-aarch32"
OPENJDK_TAG = "jdk8u${PV}-ga-aarch32-20260819"
SRCREV = "cf4c95d5f749a1386f689012fdb32ac1e1ba5d24"

PACKAGECONFIG:append:armv7a = " client"
PACKAGECONFIG:append:armv7ve = " client"

do_install:append() {
    if [ -d ${D}${JDK_HOME} ] ; then
        sed -e 's,^\(-server ERROR$\),# \1,' \
            -e 's,^-client IGNORE,-client ERROR,' \
            -e 's,ALIASED_TO -server,ALIASED_TO -client,' \
            -i ${D}${JDK_HOME}/jre/lib/${JDK_ARCH}/jvm.cfg
    fi
    if [ -d ${D}${JRE_HOME} ] ; then
        sed -e 's,^\(-server ERROR$\),# \1,' \
            -e 's,^-client IGNORE,-client ERROR,' \
            -e 's,ALIASED_TO -server,ALIASED_TO -client,' \
            -i ${D}${JRE_HOME}/lib/${JDK_ARCH}/jvm.cfg
    fi
}

JDK_ARCH:armv7a = "aarch32"
JDK_ARCH:armv7ve = "aarch32"
