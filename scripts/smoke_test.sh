#!/bin/bash

# Copyright 2022 The Fuchsia Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.


# Run this from the root of the getting-started repo with `scripts/smoke_test.sh`
set -e

emu_name=_smoke_test

is_mac() {
  [[ "$(uname -s)" == "Darwin" ]] && return 0
  return 1
}

main() {
  echo "Build starting!"
  set -x

  # clear previously fetched dependencies to ensure a clean environment
  bazel clean --expunge

  # fetch dependencies and build the samples source code 
  bazel build --config=fuchsia_x64 src:samples_repository

  # fetch an emulator image of workstation and start an emulator
  tools/ffx product-bundle list
  tools/ffx product-bundle get workstation.qemu-x64
  stop_emu

  if is_mac; then
    tools/ffx emu start --net user workstation.qemu-x64 -H  --name $emu_name
  else
    tools/ffx emu start --net tap workstation.qemu-x64 -H  --name $emu_name
  fi

  trap "stop_emu" EXIT

  # enable ffx package repository mode
  tools/ffx config set repository.server.mode ffx
  tools/ffx doctor --restart-daemon
  tools/ffx repository server start

  # register the package repository with on-demand prebuilt packages
  tools/ffx -t $emu_name target repository register -r workstation.qemu-x64 --alias fuchsia.com

  # register the package repository with these samples packages
  tools/ffx repository add-from-pm -r fuchsiasamples.com bazel-bin/src/fuchsiasamples.com.repo
  tools/ffx -t $emu_name target repository register -r fuchsiasamples.com

  # run tests on the emulator
  tools/ffx -t $emu_name test run fuchsia-pkg://fuchsiasamples.com/hello_test#meta/hello_gtest.cm
  tools/ffx -t $emu_name test run fuchsia-pkg://fuchsiasamples.com/echo_unittests#meta/echo_unittests.cm
  tools/ffx -t $emu_name test run fuchsia-pkg://fuchsiasamples.com/echo_integration_test#meta/echo_integration_test.cm

  set +x
  echo "Success!"
}

stop_emu() {
  # stop the emulator
  tools/ffx emu stop $emu_name >/dev/null 2>&1 || return 0
}

time main "$@"
