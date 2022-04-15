# Fuchsia samples using the Fuchsia SDK

This repository contains instructions and source code to build, package and run
Fuchsia samples using only the Fuchsia SDK. To update the dependencies of this
repository, follow the instructions in
[update_dependencies.md](update_dependencies.md).

## Requirements

1. Install Bazel version 4.x or later by following the instructions at https://bazel.build/install.
   In some Linux distributions, `sudo apt-get install bazel` should be enough.

2. Make sure this repository has the required submodules:

   ```
   git submodule update --recursive --init
   ```

3. Ensure that there are Fuchsia SSH keys in your host machine. You will need
   them for running the Fuchsia emulator.

   ```
    [[ -f "${HOME}/.ssh/fuchsia_ed25519" ]] || ssh-keygen -P "" -t ed25519 -f "${HOME}/.ssh/fuchsia_ed25519" -C "${USER}@$(hostname -f) Shared SSH Key for Fuchsia"

    [[ -f "${HOME}/.ssh/fuchsia_authorized_keys" ]] || ssh-keygen -y -f "${HOME}/.ssh/fuchsia_ed25519" > "${HOME}/.ssh/fuchsia_authorized_keys"
   ```

## Build, run and test the samples

Now the repository is ready to build the samples.

1. Build the samples:

   ```
   bazel build --config=fuchsia_x64 src:samples_repository
   ```

   This command will build all the samples and make them available as packages on a local Fuchsia repository.

2. Fetch an emulator image and start an emulator

   ```
   tools/ffx product-bundle get workstation.qemu-x64
   tools/ffx emu start --net tap workstation.qemu-x64
   ```
   Note: Use --net user when running on MacOS

   Note: product-bundle currently does not download the ephemeral packages,
   including the test_manager package that is needed to run tests.
   Also, if you see any errors related to gsutil, you may need to [authenticate](https://cloud.google.com/storage/docs/authentication) first.
   Temporarily, you need to perform the extra instructions below:

   ```
   mkdir -p product_bundle_pkgs && gsutil cat gs://fuchsia/development/$(tools/ffx sdk version)/packages/workstation.qemu-x64-release.tar.gz | tar xzf - -C product_bundle_pkgs
   tools/ffx repository add-from-pm -r fuchsia.com product_bundle_pkgs/amber-files
   tools/ffx target repository register -r fuchsia.com
   ```


3. Register the samples package repository

   ```
   tools/ffx repository add-from-pm -r fuchsiasamples.com bazel-bin/src/fuchsiasamples.com.repo
   tools/ffx target repository register -r fuchsiasamples.com
   ```

4. (optional) watch the device log in a separate window

   ```
   tools/ffx log
   ```

5. Run a hello world component

   ```
   tools/ffx component run fuchsia-pkg://fuchsiasamples.com/hello_world#meta/hello_world.cm --recreate
   ```

   Watch in the log that the message "Hello, World!" is printed. Modify the
   Hello world message in [src/hello_world/hello_world.cc](src/hello_world/hello_world.cc), repeat steps 1 and 3,
   and see that the log shows the new message.

6. Run the echo sample

   ```
   tools/ffx component run fuchsia-pkg://fuchsiasamples.com/echo-example#meta/echo.cm --recreate
   ```

   Watch the message "Hello, Alice, Bob, Spot!" in the log.
   Modify the FAVORITE_ANIMAL environment variable in [src/echo/meta/echo.cml](src/echo/meta/echo.cml),
   repeat steps 1 and 3 and see that the log shows the new message.

7. Run unit tests for the hello world sample

   ```
   tools/ffx test run fuchsia-pkg://fuchsiasamples.com/hello_test#meta/hello_gtest.cm
   ```

8. Run the routing sample

   ```
   tools/ffx component create /core/ffx-laboratory:echo_realm fuchsia-pkg://fuchsiasamples.com/components_routing_example#meta/echo_realm.cm
   tools/ffx component start /core/ffx-laboratory:echo_realm/echo_client
   ```

   Watch the message "Server response: Hello Fuchsia!" in the log:

   ```
   tools/ffx log --filter echo_client
   ```

9. Run integration tests for the routing sample

   ```
   tools/ffx test run fuchsia-pkg://fuchsiasamples.com/echo_integration_test#meta/echo_integration_test.cm
   ```

