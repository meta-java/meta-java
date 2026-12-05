SUMMARY = "XML pull parser API"
HOMEPAGE = "http://www.xmlpull.org"
PRIORITY = "optional"
SECTION = "libs"
LICENSE = "LicenseRef-PD"
LIC_FILES_CHKSUM = "file://LICENSE.txt;md5=f353e5a2416136a69a4a44ed3b761f65"

DEPENDS = "ant-native"

inherit java-library

S = "${UNPACKDIR}/${PN}_1_1_3_4c"

JAR = "${PN}-${PV}.jar"

# The original site is gone, use the copy archived by the Internet Archive.
SRC_URI = "\
    https://web.archive.org/web/2015id_/http://www.xmlpull.org/v1/download/xmlpull_1_1_3_4c_src.tgz \
    "

do_compile() {
    ANT_OPTS="-Dfile.encoding=iso-8859-1" ant
}

do_install() {
    cp build/lib/${PN}_1_1_3_4c.jar ${JAR}
}

SRC_URI[sha256sum] = "e17aa1a26119966258a3656a262bbba0f0b036eecb6d9bf192cf4b497686f4c3"

