DESCRIPTION = "An image for OpenJRE testing purposes"

IMAGE_FEATURES += "ssh-server-openssh package-management"

# Only meant for the testimage runtime tests, which need root login over ssh.
IMAGE_FEATURES += "allow-empty-password empty-root-password allow-root-login"

IMAGE_INSTALL = "${CORE_IMAGE_BASE_INSTALL}"

DEFAULT_TEST_SUITES:pn-${PN} = "ping ssh java"

inherit core-image
