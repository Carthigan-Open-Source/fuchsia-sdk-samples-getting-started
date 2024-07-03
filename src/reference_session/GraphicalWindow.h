// Copyright 2024 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef FUCHSIA_SDK_EXAMPLES_GRAPHICAL_WINDOW_H_
#define FUCHSIA_SDK_EXAMPLES_GRAPHICAL_WINDOW_H_

#include <fidl/fuchsia.element/cpp/fidl.h>
#include <fidl/fuchsia.ui.composition/cpp/fidl.h>
#include <fidl/fuchsia.ui.views/cpp/fidl.h>
#include <lib/async-loop/cpp/loop.h>
#include <lib/async-loop/default.h>
#include <lib/fidl/cpp/binding_set.h>

class GraphicalWindow {
 public:
  GraphicalWindow();
  void Initialize();
 private:
  fidl::SyncClient<fuchsia_ui_composition::Flatland> flatland_;
  fidl::SyncClient<fuchsia_ui_composition::ParentViewportWatcher> parent_watcher_;

  static constexpr uint64_t kRootTransformId = 1;
};

#endif // FUCHSIA_SDK_EXAMPLES_GRAPHICAL_WINDOW_H_
