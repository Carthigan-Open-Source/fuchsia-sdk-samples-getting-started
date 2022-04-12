# Updating dependencies

This repository contains a few external dependencies:

* Fuchsia Bazel SDK
* Fuchsia Core SDK
* Clang
* Google Testing and Mocking Framework

This document provides simple instructions on how to update these dependencies to newer versions.

## How to update

### Fuchsia Bazel SDK (sdk-integration)

> **When to update**: the `getting-started` sample (this repo) automatically tracks a stable-ish
> branch of sdk-integration. Please coordinate with the repository owners
> before sending any change to the sandbox/training_1 branch. Open a new bug in [fxbug.dev](https://bugs.fuchsia.dev/p/fuchsia/issues/entry?template=Bazel)

This repo tracks a stable-ish branch of the Fuchsia Bazel SDK. In order to
update the sdk-integration stable-ish branch with newer commits from its main
branch, you need to follow the steps below:

* `git clone https://fuchsia.googlesource.com/sdk-integration`

* `cd sdk-integration`

* `git switch sandbox/training_1`

* For each commit you need to cherry-pick: `git cherry-pick <HASH>`

In a separate directory, ensure that this change works:

* `git clone https://fuchsia.googlesource.com/sdk-samples/getting-started`

* `cd getting-started`

* Follow the instructions in README.md, but on every `bazel`
  invocation, you should append the following argument. Replace
  `SDK_INTEGRATION_DIR` with the **absolute** path of where you have the
  modified sdk-integration repo from the steps above.
  `--override_repository=rules_fuchsia=SDK_INTEGRATION_DIR/bazel_rules_fuchsia`

If all looks good, send a CL:

* `git push origin HEAD:refs/for/sandbox/training_1`

* Get a review and merge the cherry-pick(s).

When merged, the getting-started repo will automatically pick up the new changes since Bazel is set to track the branch.

### Fuchsia Core SDK

> **When to update**: Please coordinate with the repository owners before
> sending updates to the Core SDK. If needed, open a new bug in [fxbug.dev](https://bugs.fuchsia.dev/p/fuchsia/issues/entry?template=Bazel)

* Navigate to [linux SDK repo](https://chrome-infra-packages.appspot.com/p/fuchsia/sdk/core/linux-amd64/+/)

* Find the entry with the label "latest" in the "Instances" list. Click on it.

* Take note of the "SHA256" field, something like "52c90bdf7a7bdc1352dd0de93ceea53a260b391a3d1e81ca20c909a60686753c"

* Take note of the "version" field, something like "7.20220411.3.1"

* Navigate to [Mac SDK repo](https://chrome-infra-packages.appspot.com/p/fuchsia/sdk/core/mac-amd64/+/)

* find the entry with the label "latest" in the "Instances" list

* Ensure that the "version" field is identical to the Linux version you found
  above. If they are different, go back to the "Instances" list and find one
  version that has both Mac and Linux instances.

* Take note of the "SHA256" field

* Open the [WORKSPACE.bazel](WORKSPACE.bazel) file
* Update the `fuchsia_sdk_repository` rule accordingly:
  * The `version` should be pasted in `cipd_tag`
  * The `SHA256` for Linux should be pasted in `linux`
  * The `SHA256` for Mac should be pasted in `mac`

* Follow the instructions in the [After a version update](#sending) section

### Clang

> **When to update**: Frequent updates are not required.

* Navigate to [linux clang repo](https://chrome-infra-packages.appspot.com/p/fuchsia/third_party/clang/linux-amd64/+/)

* Find the entry with the label "latest" in the "Instances" list. Click on it.

* Take note of the "SHA256" field, something like `52c90bdf7a7bdc1352dd0de93ceea53a260b391a3d1e81ca20c909a60686753c`

* Take note of the "version" field, something like
  `git_revision:c9e46219f38da5c3fbfe41012173dc893516826e`

* Navigate to [Mac clang repo](https://chrome-infra-packages.appspot.com/p/fuchsia/third_party/clang/mac-amd64/+/)

* find the entry with the label "latest" in the "Instances" list

* Ensure that the "version" field is identical to the Linux version you found
  above. If they are different, go back to the "Instances" list and find one
  version that has both Mac and Linux instances.

* Take note of the "SHA256" field

* Open the [WORKSPACE.bazel](WORKSPACE.bazel) file
* Update the `fuchsia_clang_repository` rule accordingly:
  * The `version` should be pasted in `cipd_tag`
  * The `SHA256` for Linux should be pasted in `linux`
  * The `SHA256` for Mac should be pasted in `mac`

* Follow the instructions in the [After a version update](#sending) section

### Google Testing and Mocking Framework

> **When to update**: Frequent updates are not required.

* Checkout the
  [googletest](https://fuchsia.googlesource.com/third_party/github.com/google/googletest/)
  repository in a separate location.

* Checkout the proper branch: `git switch sandbox/fuchsia_bazel_sdk`

* Cherry-pick changes from the main branch, or make new changes, get them merged
  in the `fuchsia_bazel_sdk` branch.


## After a version update {#sending}

* Clean the Bazel cache: `bazel clean --expunge`

* Follow the instructions in the [README](README.md) to validate if the samples build and run

* Send a CL and request review from one of the owners of the repository.

