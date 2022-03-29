# Fuchsia samples using the Fuchsia SDK

This repository contains instructions and source code to build, package and run
Fuchsia samples using only the Fuchsia SDK.

## Requirements

1. Install a recent version of Bazel by following the instructions at https://bazel.build/install

2. Make sure this repository has the required submodules:

  ```
  git submodule update --recursive --init
  ```

## Build and package the samples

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

3. Register the samples package repository

  ```
  tools/ffx repository add-from-pm -r fuchsiasamples.com bazel-bin/src/fuchsiasamples.com.repo
  tools/ffx target repository register -r fuchsiasamples.com
  ```

3. (optional) watch the device log in a separate window

  ```
  tools/ffx log
  ```

4. Run the hello world component

  ```
  tools/ffx component run fuchsia-pkg://fuchsiasamples.com/hello_world#meta/hello_world.cm --recreate
  ```

  Watch in the log that the message "Hello, World!" is printed. Modify the
  Hello world message in src/hello_world/hello_world.cc, repeat steps 1, 2 and 4,
  and see that the log shows the new message.

