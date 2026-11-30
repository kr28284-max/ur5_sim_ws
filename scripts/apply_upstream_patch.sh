#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
workspace_dir="$(cd -- "${script_dir}/.." && pwd)"
upstream_dir="${workspace_dir}/src/UR5e_robotiq85_pick-place"
patch_file="${workspace_dir}/patches/ur5e_robotiq85_sim_fixes.patch"
expected_commit="4455566b3ec6a4b1983aef8d0553eef3ea9d9fcd"

git -C "${workspace_dir}" submodule update --init --recursive

actual_commit="$(git -C "${upstream_dir}" rev-parse HEAD)"
if [[ "${actual_commit}" != "${expected_commit}" ]]; then
  echo "Unexpected upstream commit: ${actual_commit}" >&2
  echo "Expected: ${expected_commit}" >&2
  exit 1
fi

if git -C "${upstream_dir}" apply --check "${patch_file}"; then
  git -C "${upstream_dir}" apply "${patch_file}"
  echo "Applied UR5e/Robotiq simulation fixes."
elif git -C "${upstream_dir}" apply --reverse --check "${patch_file}"; then
  echo "UR5e/Robotiq simulation fixes are already applied."
else
  echo "Patch cannot be applied cleanly; inspect the upstream working tree." >&2
  exit 1
fi
