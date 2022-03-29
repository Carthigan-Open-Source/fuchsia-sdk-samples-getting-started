// Copyright 2022 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <cstdlib>
#include <iostream>
#include <string>
#include <unistd.h>

#include <lib/syslog/global.h>
#include "echo_component.h"

int main(int argc, const char* argv[], char* envp[]) {
  // Read program arguments, and exclude the binary name in argv[0]
  std::vector<std::string> arguments;
  arguments.resize(0);
  for (int i = 1; i < argc; i++) {
    arguments.push_back(argv[i]);
  }

  // Include environment variables
  const char* favorite_animal = std::getenv("FAVORITE_ANIMAL");
  if (favorite_animal != NULL) {
    arguments.push_back(favorite_animal);
  }

  // Print a greeting to syslog
  // FX_LOGS(INFO) << "Hello, " << echo::greeting(arguments) << "!" <<
  // std::endl;
  std::string output = "Hello, ";
  output += echo::greeting(arguments);
  FX_LOG(INFO, NULL, output.c_str());
  sleep(1);
  return 0;
}
