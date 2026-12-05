# AGENTS.md — meta-java

Guidance for AI agents working in the `meta-java` repository, on the
`scarthgap` (5.0) stable branch.

## Stable branch rules

- Only backports of commits already merged on master, fixes for
  problems that do not exist on master, and security fixes. No new
  features or version upgrades; those go to master.
- Backport with `git cherry-pick -x <master-sha>` so the commit carries
  a `(cherry picked from commit <sha>)` line. Adapt the change to what
  scarthgap provides rather than pulling in newer OE-Core/BitBake features.
- Base work on `origin/scarthgap` and test against the scarthgap branches of
  openembedded-core and meta-openembedded.

## Making changes

- Review happens on the **mailing list**
  (yocto-patches@lists.yoctoproject.org), see CONTRIBUTING.md. GitHub pull
  requests and GitLab merge requests are accepted, but the maintainer sends
  them to the list before merging, so follow the mailing list conventions
  below rather than GitHub PR conventions.
- One Git commit per logical change (e.g., one commit per recipe added/upgraded).
- Commit message format:
  - Summary line prefixed with the recipe name or short file path,
    e.g. `openjdk-8: upgrade 272 -> 504` or `layer.conf: fix typo`.
    If the commit touches multiple recipes, list them comma separated,
    e.g. `jsch,xerces-j:`.
    Check `git log --oneline <path>` for the prefix convention already in use.
  - Do **not** put the `[meta-java]` or `[scarthgap]` tags in the commit
    summary line; they belong in the email subject only (see below).
  - Body explains what/why/how, and how it was tested.
  - Prefer explaining *why* a change was made over restating what's
    already visible in the diff, unless the diff is long/hard to follow
    or the reason for the change isn't known — in those cases, summarize
    what changed instead.
  - Be succinct: use as few sentences and lines as possible while still
    covering what/why/how. Cut restatements, filler, and any detail a
    reviewer wouldn't need (e.g. exact test-run counts, step-by-step
    narration). One short paragraph is usually enough; only add a second
    if a distinct point (e.g. testing) needs it.
  - The most relevant information about the change should be presented first.
  - Reference bugs as `[YOCTO #1234]` when applicable.
  - Use `Reported-by`, `Suggested-by`, `Tested-by`, `Reviewed-by`, `Cc` tags
    where relevant.
- Email subject format:
  - The layer tag comes first, then the branch tag and the `[PATCH]` tag,
    with no spaces between them: `[meta-java][scarthgap][PATCH 1/3] recipe: summary`.
  - Generate it with
    `git format-patch --subject-prefix="meta-java][scarthgap][PATCH" origin/scarthgap`;
    add `-v2` etc. for rerolls (`[meta-java][scarthgap][PATCH v2 x/y]`).
- Patch files added to a recipe must carry an `Upstream-Status:` line.
- Build-test every changed recipe. For changes to the JDK/JRE, also run the
  OEQA runtime tests in lib/oeqa/runtime/cases with testimage (see README).

### AI-generated code

- **Mandatory**: any AI-generated code/commit must add an `AI-Generated:`
  tag line in the commit message, placed *before* `Signed-off-by` (if present),
  naming the tool used, e.g.:

  ```
  component: Add the ability to ...

  AI-Generated: Uses Claude Code
  ```

- Also add a code comment or other in-patch indication that the code is
  AI-generated (recommended, not just the commit tag).
- **Mandatory** Do not automatically add a `Signed-off-by`. This tag must
  always be written by the human contributor, never by the AI tool — the
  DCO/Developer's Statement of Origin still applies in full.
- Contributor is responsible for confirming the AI tool's terms don't
  conflict with the project's open source license/IP policy, and that
  any third-party copyrighted material in the AI output is properly
  licensed before contributing it. See the Linux Foundation generative AI
  guidance: https://www.linuxfoundation.org/legal/generative-ai.
- `Co-authored-by` should be omitted in favor of the `AI-Generated` tag.

When in doubt about a convention, grep `git log --oneline <path>` in the
target repo for precedent before inventing a new style.
