// Copyright 2024 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>
#include <iostream>

#include "hello_fuchsia.h"

int main() {
  std::cout << "Welcome to Fuchsia!" << std::endl;

  // Here, you can change the message that you want to display on the tools/ffx logs!
  std::string message = "Develop on Fuchsia!";

  YourMessage(message);

  while (true) {
    continue;
  }

  return 0;
}
