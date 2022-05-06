#!/bin/bash
set -e

main() {
  root_dir=$( cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd )
  tool_name=$( basename "${BASH_SOURCE[0]}" )
  bazel_project="$(basename "$root_dir")"
  bazel_dir="${root_dir}/bazel-${bazel_project}"
  if [[ ! -d "${bazel_dir}" ]]; then
    echo >&2 "INFO: Cannot find the Fuchsia SDK toolchain, attempting to fetch it..."
    bazel build @fuchsia_sdk//:fuchsia_toolchain_sdk
  fi
  tool_path="${bazel_dir}/external/fuchsia_sdk/tools/x64/${tool_name}"
  "${tool_path}" "$@"
}
main "$@"

