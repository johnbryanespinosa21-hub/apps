// SPDX-FileCopyrightText: 2026 Raye Linux
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "cards.h"

namespace Raye::Graphics
{

struct IntelReading {
    int requestedMhz = -1;
    int actualMhz = -1;
    int minMhz = -1;
    int maxMhz = -1;
    qint64 rc6ResidencyMs = -1;
};

IntelReading readIntelReading(const Card &card);

} // namespace Raye::Graphics
