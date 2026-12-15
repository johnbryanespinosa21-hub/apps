// SPDX-FileCopyrightText: 2026 Raye Linux
// SPDX-License-Identifier: GPL-3.0-or-later

#include "intel.h"
#include <QFileInfo>

namespace Raye::Graphics
{

IntelReading readIntelReading(const Card &card)
{
    IntelReading reading;

    const QString drmCard = QFileInfo(card.device).absolutePath();
    const QString gt = drmCard + QStringLiteral("/gt/gt0/");

    reading.requestedMhz =
        static_cast<int>(readNumber(gt + QStringLiteral("rps_cur_freq_mhz")));

    reading.actualMhz =
        static_cast<int>(readNumber(gt + QStringLiteral("rps_act_freq_mhz")));

    reading.minMhz =
        static_cast<int>(readNumber(gt + QStringLiteral("rps_min_freq_mhz")));

    reading.maxMhz =
        static_cast<int>(readNumber(gt + QStringLiteral("rps_max_freq_mhz")));

    reading.rc6ResidencyMs =
        readNumber(gt + QStringLiteral("rc6_residency_ms"));

    return reading;
}

} // namespace Raye::Graphics
