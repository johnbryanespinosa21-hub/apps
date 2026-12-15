// SPDX-FileCopyrightText: 2026 Raye Linux
// SPDX-License-Identifier: GPL-3.0-or-later

#include "intel.h"
#include "fakecards.h"

#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include <QtTest>

using namespace Raye::Graphics;

class IntelTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void handlesMissingReadings()
    {
        QTemporaryDir temp;
        QVERIFY(temp.isValid());

        Fake::intel(temp.path());

        const auto cards = findCards(temp.path());
        QCOMPARE(cards.size(), 1);

        const QString drmCard = QFileInfo(cards.first().device).absolutePath();
        const QString gt = drmCard + QStringLiteral("/gt/gt0/");

        QVERIFY(QFile::remove(gt + QStringLiteral("rps_act_freq_mhz")));

        const IntelReading reading = readIntelReading(cards.first());

        QCOMPARE(reading.actualMhz, -1);
        QCOMPARE(reading.requestedMhz, 500);
    }

    void readsFrequencies()
    {
        QTemporaryDir temp;
        QVERIFY(temp.isValid());

        Fake::intel(temp.path());

        const auto cards = findCards(temp.path());
        QCOMPARE(cards.size(), 1);

        const IntelReading reading = readIntelReading(cards.first());

        QCOMPARE(reading.requestedMhz, 500);
        QCOMPARE(reading.actualMhz, 300);
        QCOMPARE(reading.minMhz, 300);
        QCOMPARE(reading.maxMhz, 900);
        QCOMPARE(reading.rc6ResidencyMs, qint64(2958653));
    }
};

QTEST_GUILESS_MAIN(IntelTest)

#include "test_intel.moc"
