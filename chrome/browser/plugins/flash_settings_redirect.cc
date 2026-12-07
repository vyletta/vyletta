// Copyright 2026 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/plugins/flash_settings_redirect.h"

#include <utility>
#include <vector>

#include "base/bind.h"
#include "base/callback.h"
#include "base/memory/ref_counted.h"
#include "base/optional.h"
#include "content/public/browser/browser_thread.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "mojo/public/cpp/bindings/remote.h"
#include "net/http/http_request_headers.h"
#include "net/http/http_response_headers.h"
#include "net/url_request/redirect_info.h"
#include "services/network/public/cpp/resource_request.h"
#include "services/network/public/mojom/url_loader.mojom.h"
#include "services/network/public/mojom/url_response_head.mojom.h"
#include "url/gurl.h"

namespace {

constexpr char kFlashSettingsHelpUrl[] =
    "https://www.macromedia.com/support/documentation/en/flashplayer/help/"
    "settings_manager.html";

bool IsFlashSettingsGoUrl(const GURL& url) {
  return url.SchemeIs("https") &&
         url.host_piece() == "www.macromedia.com" &&
         url.path_piece() == "/go/player_settings_en";
}

class RedirectURLLoader : public network::mojom::URLLoader {
 public:
  RedirectURLLoader(
      const network::ResourceRequest& original_request,
      const GURL& new_url,
      mojo::PendingReceiver<network::mojom::URLLoader> loader_receiver,
      mojo::PendingRemote<network::mojom::URLLoaderClient> client_remote)
      : loader_receiver_(this, std::move(loader_receiver)),
        client_(std::move(client_remote)) {
    loader_receiver_.set_disconnect_handler(
        base::BindOnce(&RedirectURLLoader::OnDisconnect,
                       base::Unretained(this)));

    net::RedirectInfo redirect_info = net::RedirectInfo::ComputeRedirectInfo(
        original_request.method, original_request.url,
        original_request.site_for_cookies,
        net::RedirectInfo::FirstPartyURLPolicy::UPDATE_URL_ON_REDIRECT,
        original_request.referrer_policy, original_request.referrer.spec(),
        307, new_url,
        /*first_party_for_cookies_outdated=*/base::nullopt,
        /*insecure_scheme_was_upgraded=*/false,
        /*copy_fragment=*/true,
        /*is_signed_exchange_fallback_redirect=*/false);

    auto response_head = network::mojom::URLResponseHead::New();
    response_head->headers = base::MakeRefCounted<net::HttpResponseHeaders>(
        "HTTP/1.1 307 Temporary Redirect\r\n");
    response_head->headers->AddHeader("Location", new_url.spec());

    client_->OnReceiveRedirect(redirect_info, std::move(response_head));
  }

  RedirectURLLoader(const RedirectURLLoader&) = delete;
  RedirectURLLoader& operator=(const RedirectURLLoader&) = delete;
  ~RedirectURLLoader() override = default;

  // network::mojom::URLLoader:
  void FollowRedirect(
      const std::vector<std::string>& removed_headers,
      const net::HttpRequestHeaders& modified_headers,
      const net::HttpRequestHeaders& modified_cors_exempt_headers,
      const base::Optional<GURL>& new_url) override {
    loader_receiver_.reset();
    client_.reset();
  }

  void SetPriority(net::RequestPriority priority,
                   int32_t intra_priority_value) override {}
  void PauseReadingBodyFromNet() override {}
  void ResumeReadingBodyFromNet() override {}

 private:
  void OnDisconnect() { delete this; }

  mojo::Receiver<network::mojom::URLLoader> loader_receiver_;
  mojo::Remote<network::mojom::URLLoaderClient> client_;
};

void StartRedirectLoader(
    const GURL& new_url,
    const network::ResourceRequest& resource_request,
    mojo::PendingReceiver<network::mojom::URLLoader> receiver,
    mojo::PendingRemote<network::mojom::URLLoaderClient> client) {
  new RedirectURLLoader(resource_request, new_url, std::move(receiver),
                        std::move(client));
}

}  // namespace

FlashSettingsRedirect::FlashSettingsRedirect() = default;
FlashSettingsRedirect::~FlashSettingsRedirect() = default;

void FlashSettingsRedirect::MaybeCreateLoader(
    const network::ResourceRequest& tentative_resource_request,
    content::BrowserContext* browser_context,
    LoaderCallback callback) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);

  if (!IsFlashSettingsGoUrl(tentative_resource_request.url)) {
    std::move(callback).Run({});
    return;
  }

  std::move(callback).Run(
      base::BindOnce(&StartRedirectLoader, GURL(kFlashSettingsHelpUrl)));
}