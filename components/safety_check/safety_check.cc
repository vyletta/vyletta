// Copyright 2020 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "components/safety_check/safety_check.h"

namespace safety_check {

SafetyCheck::SafetyCheck(SafetyCheckHandlerInterface* handler)
    : handler_(handler) {
  DCHECK(handler_);
}

SafetyCheck::~SafetyCheck() = default;

void SafetyCheck::CheckSafeBrowsing(PrefService* pref_service) {
  handler_->OnSafeBrowsingCheckResult(SafeBrowsingStatus::kDisabled);
}

}  // namespace safety_check
