// Copyright 2024 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <fidl/fuchsia.ui.composition/cpp/fidl.h>
#include <fidl/fuchsia.ui.views/cpp/fidl.h>
#include <lib/sys/cpp/component_context.h>
#include <lib/ui/scenic/cpp/view_creation_tokens.h>
#include <lib/ui/scenic/cpp/view_identity.h>
#include <lib/component/incoming/cpp/protocol.h>
#include <lib/async-loop/cpp/loop.h>
#include <lib/async-loop/default.h>
#include <lib/fidl/cpp/wire/internal/thenable.h>
#include <lib/fidl/cpp/interface_ptr.h>
#include <lib/syslog/logger.h>
#include <lib/syslog/global.h>
#include <zircon/rights.h>
#include <zircon/status.h>

#include <cstdint>
#include <iostream>

#include "GraphicalWindow.h"

constexpr char kLogTag[] = "reference_session";

GraphicalWindow::GraphicalWindow() {
    Initialize();
}

void GraphicalWindow::Initialize() {
    FX_LOG(INFO, kLogTag, "Function entered initialize");
    auto [view_token, parent_viewport_token] = scenic::ViewCreationTokenPair::New();

    fidl::SyncClient<fuchsia_element::GraphicalPresenter> presenter;
    {
        auto client_end = component::Connect<fuchsia_element::GraphicalPresenter>();
        if (client_end.is_error()) {
            FX_LOGF(ERROR, "kLogTag", "Unable to connect to fuchsia_element::Presenter protocol: %s", client_end.status_string());
        }
        presenter.Bind(std::move(*client_end));
    }
    FX_LOG(INFO, kLogTag, "Presenter Binded");

    fuchsia_element::ViewSpec view_spec;
    view_spec.viewport_creation_token(
        fuchsia_ui_views::ViewportCreationToken(std::move(parent_viewport_token.value)));

    FX_LOG(INFO, kLogTag, "View Presented");

    {
        auto client_end = component::Connect<fuchsia_ui_composition::Flatland>();
        if (client_end.is_error()) {
            FX_LOGF(ERROR, kLogTag, "Unable to connect to fuchsia_ui_composition::Flatland protocol: %s",
                     client_end.status_string());
        }
        flatland_.Bind(std::move(*client_end));
    }

    FX_LOG(INFO, kLogTag, "Connected to Flatland");

    auto view_identity = scenic::NewViewIdentityOnCreation();

    fidl::SyncClient<fuchsia_ui_composition::ParentViewportWatcher> parent_viewport_watcher_;

    auto parent_viewport_watcher_endpoints =
      fidl::CreateEndpoints<fuchsia_ui_composition::ParentViewportWatcher>();

    auto [parent_viewport_watcher_client_end, parent_viewport_watcher_server_end] =
      std::move(parent_viewport_watcher_endpoints.value());
    parent_viewport_watcher_.Bind(std::move(parent_viewport_watcher_client_end));

    auto create = flatland_->CreateView({{.token = std::move(view_token.value),
                    .parent_viewport_watcher = std::move(parent_viewport_watcher_server_end)}});

    if (create.is_error()) {
        FX_LOGF(ERROR, kLogTag, "Unable to run Create View: %s", create.error_value().status_string());
    }

    FX_LOG(INFO, kLogTag, "View Created");

    auto createTransform = flatland_->CreateTransform(fuchsia_ui_composition::TransformId({.value = kRootTransformId}));
    if (createTransform.is_error()) {
        FX_LOGF(ERROR, kLogTag, "Unable to run Create Transform: %s", createTransform.error_value().status_string());
    };

    auto rootTransform =  flatland_->SetRootTransform(fuchsia_ui_composition::TransformId({.value = kRootTransformId}));
    if (rootTransform.is_error()) {
        FX_LOGF(ERROR, kLogTag, "Unable to run Root Transform: %s", rootTransform.error_value().status_string());
    };

    FX_LOG(INFO, kLogTag, "Transform Created");

    const fuchsia_ui_composition::ContentId kFilledRectId = {1};

    auto createRect = flatland_->CreateFilledRect(kFilledRectId);
    if (createRect.is_error()) {
        FX_LOGF(ERROR, kLogTag, "Unable to Create Rectangle");
    };

    auto setFill = flatland_->SetSolidFill({{kFilledRectId, {1, 0, 1, 1} /* The color fuchsia*/,
                              {200, 100} /* size */}});
    if (setFill.is_error()) {
        FX_LOGF(ERROR, kLogTag, "Unable to Set Solid Fill");
    };

    auto setContent = flatland_->SetContent({{fuchsia_ui_composition::TransformId({.value = kRootTransformId}),
                          kFilledRectId}});
    if (setContent.is_error()) {
        FX_LOGF(ERROR, kLogTag, "Unable to Set Content");
    };

    FX_LOG(INFO, kLogTag, "Content Created");

    auto presentFlatland = flatland_->Present(fuchsia_ui_composition::PresentArgs{});
    if (presentFlatland.is_error()){
        FX_LOGF(ERROR, kLogTag, "Unable to present Flatland: %s", presentFlatland.error_value().status_string());
    }

    FX_LOG(INFO, kLogTag, "View Presented!");

    auto result = presenter->PresentView({{.view_spec = std::move(view_spec)}});

    if (result.is_error()) {
        FX_LOGF(ERROR, kLogTag, "PresentView failed:");
    }
}
