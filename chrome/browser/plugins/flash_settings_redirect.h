// Copyright 2026 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_PLUGINS_FLASH_SETTINGS_REDIRECT_H_
#define CHROME_BROWSER_PLUGINS_FLASH_SETTINGS_REDIRECT_H_

#include "base/macros.h"
#include "content/public/browser/url_loader_request_interceptor.h"

namespace content {
class BrowserContext;
}  // namespace content

namespace network {
struct ResourceRequest;
}  // namespace network

// Intercepts requests for the legacy Flash Player settings /go/ URL and
// redirects them to the working documentation page.
class FlashSettingsRedirect : public content::URLLoaderRequestInterceptor {
 public:
  FlashSettingsRedirect();
  FlashSettingsRedirect(const FlashSettingsRedirect&) = delete;
  FlashSettingsRedirect& operator=(const FlashSettingsRedirect&) = delete;
  ~FlashSettingsRedirect() override;

  // content::URLLoaderRequestInterceptor:
  void MaybeCreateLoader(
      const network::ResourceRequest& tentative_resource_request,
      content::BrowserContext* browser_context,
      LoaderCallback callback) override;
};

#endif  // CHROME_BROWSER_PLUGINS_FLASH_SETTINGS_REDIRECT_H_