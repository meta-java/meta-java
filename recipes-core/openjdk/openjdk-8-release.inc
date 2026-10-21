require openjdk-8-release-common.inc

# ARMv7 uses the aarch32 port, see openjdk-8-release-aarch32.inc.
COMPATIBLE_HOST:armv7a = "^$"
COMPATIBLE_HOST:armv7ve = "^$"

# jdk8u504-ga
SRCREV = "4efe36434f44bafb854e602ccbbe1b5696fce1a2"
