meta-java contribution guidelines
=================================

This is the blacksail (6.1) stable branch
-----------------------------------------

The blacksail branch only takes backports of changes already merged on master,
fixes for problems that do not exist on master, and security fixes. New
features and version upgrades go to master. Send changes for master first,
then the backport.

Mark backported commits with a "(cherry picked from commit <sha>)" line,
referring to the master commit (`git cherry-pick -x`).

Use "blacksail" in the subject prefix, for example:

    git format-patch -M -s --subject-prefix='meta-java][blacksail][PATCH' -1

and base patches on the blacksail branch (origin/blacksail).

Contributing via GitLab.com
---------------------------

To contribute to this layer you may fork the repository and create a merge
request at https://gitlab.com/meta-java/meta-java.

Please refer to: https://docs.gitlab.com/ee/user/project/merge_requests/
for more information on merge requests in GitLab.

Before a merge request is merged, the maintainer sends it to the mailing
list for review.

Each commit must carry a Signed-off-by line with your legal name and email
address, not just your GitLab user ID or a GitLab noreply address. Set
user.name and user.email in git and use `git commit -s`. The maintainer
sends your commits to the mailing list with that sign-off.

Contributing via GitHub.com
---------------------------

To contribute to this layer you may fork the repository and create a pull
request at https://github.com/meta-java/meta-java.

Please refer to:
https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/proposing-changes-to-your-work-with-pull-requests/creating-a-pull-request-from-a-fork
for more information on pull requests in GitHub.

Before a pull request is merged, the maintainer sends it to the mailing
list for review.

Each commit must carry a Signed-off-by line with your legal name and email
address, not just your GitHub user ID or a GitHub noreply address. Set
user.name and user.email in git and use `git commit -s`. The maintainer
sends your commits to the mailing list with that sign-off.

Contributing via E-Mail
-----------------------

To contribute to this layer you may submit the patches for review to the
mailing list (yocto-patches@lists.yoctoproject.org).

Please refer to:
https://docs.yoctoproject.org/contributor-guide/submit-changes.html

for some useful guidelines to be followed when submitting patches.

Mailing list:

    https://lists.yoctoproject.org/g/yocto-patches

Mailing list archive:

    https://lore.kernel.org/yocto-patches/

Source code:

    https://git.yoctoproject.org/meta-java

When creating single patches, please use something like:

    git format-patch -M -s --subject-prefix='meta-java][PATCH' -1

When creating a patch series, please add a cover letter describing it shortly.
Therefore use something like:

    git format-patch -M -s --cover-letter --subject-prefix='meta-java][PATCH' origin

When sending patches, please use something like:

    git send-email --to yocto-patches@lists.yoctoproject.org <generated patch(es)>

Please add the layer maintainer to CC:

  Tim Orling <tim.orling@konsulko.com>
