// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "base/command_line.h"
#include "chrome/common/chrome_content_client.h"
#include "components/ungoogled/ungoogled_switches.h"

#if defined(GOOGLE_CHROME_BUILD)
const base::FilePath::CharType ChromeContentClient::kNotPresent[] =
    FILE_PATH_LITERAL("internal-not-yet-present");
#endif

#if BUILDFLAG(ENABLE_NACL)
const base::FilePath::CharType ChromeContentClient::kNaClPluginFileName[] =
    FILE_PATH_LITERAL("internal-nacl-plugin");
#endif

namespace {

const char kChromePDFExtensionPluginName[] =
    "Chrome PDF Viewer";
const char kChromePDFInternalPluginName[] =
    "Chrome PDF Plugin";
const char kEdgePDFExtensionPluginName[] =
    "Microsoft Edge PDF Viewer";
const char kEdgePDFInternalPluginName[] =
    "Microsoft Edge PDF Plugin";
const char kChromiumPDFExtensionPluginName[] =
    "Chromium PDF Viewer";
const char kChromiumPDFInternalPluginName[] =
    "Chromium PDF Plugin";

} // namespace

// static
const char *ChromeContentClient::GetPDFExtensionPluginName() {
  const base::CommandLine& command_line =
      *base::CommandLine::ForCurrentProcess();
  if (command_line.HasSwitch(switches::kPDFPluginName)) {
    std::string switch_value = command_line.GetSwitchValueASCII(switches::kPDFPluginName);
    if (switch_value == "edge") {
      return kEdgePDFExtensionPluginName;
    } else if (switch_value == "chrome") {
      return kChromePDFExtensionPluginName;
    }
  }
  return kChromiumPDFExtensionPluginName;
}

// static
const char *ChromeContentClient::GetPDFInternalPluginName() {
  const base::CommandLine& command_line =
      *base::CommandLine::ForCurrentProcess();
  if (command_line.HasSwitch(switches::kPDFPluginName)) {
    std::string switch_value = command_line.GetSwitchValueASCII(switches::kPDFPluginName);
    if (switch_value == "edge") {
      return kEdgePDFInternalPluginName;
    } else if (switch_value == "chrome") {
      return kChromePDFInternalPluginName;
    }
  }
  return kChromiumPDFInternalPluginName;
}

const base::FilePath::CharType ChromeContentClient::kPDFPluginPath[] =
    FILE_PATH_LITERAL("internal-pdf-viewer");
