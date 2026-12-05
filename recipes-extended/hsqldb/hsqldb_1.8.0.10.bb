SUMMARY = "Lightweight 100% Java SQL Database Engine"
LICENSE = "BSD-3-Clause AND LicenseRef-HypersonicSQL"
LIC_FILES_CHKSUM = " \
    file://doc/hsqldb_lic.txt;md5=beb9a0581941064345aba5de7e519d53 \
    file://doc/hypersonic_lic.txt;md5=778452795343df6f459b725185966888 \
"
NO_GENERIC_LICENSE[HypersonicSQL] = "doc/hypersonic_lic.txt"
AUTHOR = "HSQLDB Development Group"
HOMEPAGE = "http://hsqldb.org"

SRC_URI = " \
    ${SOURCEFORGE_MIRROR}/hsqldb/hsqldb_1_8_0_10.zip \
    file://0001-jdbc-enable-the-JDBC-4.0-methods.patch \
    file://0002-jdbc-add-the-JDBC-4.1-methods.patch \
    file://0003-Ignore-SCRIPT-commands-in-script-and-log-files.patch \
    file://0004-LockFile-backport-from-1.8.1.patch \
    file://0005-Read-textdb.allow_full_path-only-as-a-system-property.patch \
    file://0006-No-text-table-files-for-a-database-with-custom-file-access.patch \
    file://0007-Do-not-allow-all-Java-methods-by-default.patch \
"

S = "${UNPACKDIR}/${PN}"

inherit java-library

DEPENDS = "fastjar-native servlet2.4"

do_compile() {
    # Build instructions according to build/buildJDK14.bat
    mkdir -p classes

    oe_makeclasspath cp -s servlet-api-2.4

    javac -sourcepath src -cp $cp -d classes `find src -name "*.java" -and -not -wholename "*test*"`

    mkdir -p classes/org/hsqldb/util
    mkdir -p classes/org/hsqldb/util/sqltool
    mkdir -p classes/org/hsqldb/resources

    cp src/org/hsqldb/util/*.gif classes/org/hsqldb/util/
    cp src/org/hsqldb/util/*.png classes/org/hsqldb/util/
    cp src/org/hsqldb/util/*.properties classes/org/hsqldb/util/
    cp src/org/hsqldb/util/sqltool/*.text classes/org/hsqldb/util/sqltool/

    cp src/org/hsqldb/resources/*.properties classes/org/hsqldb/resources

    fastjar -C classes -c -f ${JARFILENAME} .
}

SRC_URI[sha256sum] = "d30b13f4ba2e3b6a2d4f020c0dee0a9fb9fc6fbcc2d561f36b78da4bf3802370"

