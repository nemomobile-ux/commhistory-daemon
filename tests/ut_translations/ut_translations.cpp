/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include <QCoreApplication>
#include <QLocale>
#include <QScopedPointer>
#include <QTranslator>
#include <QtTest>

#include "../../src/locstrings.h"

class Ut_Translations : public QObject
{
    Q_OBJECT

private slots:
    void cleanup();
    void missedCalls_data();
    void missedCalls();

private:
    void load(const QString &localeName);

    QScopedPointer<QTranslator> m_engineeringEnglish;
    QScopedPointer<QTranslator> m_translator;
};

// Same order as main.cpp: engineering English first, the language of the locale on top of it.
void Ut_Translations::load(const QString &localeName)
{
    m_engineeringEnglish.reset(new QTranslator);
    QVERIFY(m_engineeringEnglish->load("commhistoryd_eng_en", TRANSLATIONS_DIR));
    m_translator.reset(new QTranslator);
    QVERIFY2(m_translator->load(QLocale(localeName), "commhistoryd", "-", TRANSLATIONS_DIR),
             qPrintable("no commhistoryd catalog for " + localeName));
    QCoreApplication::installTranslator(m_engineeringEnglish.data());
    QCoreApplication::installTranslator(m_translator.data());
}

void Ut_Translations::cleanup()
{
    m_translator.reset();
    m_engineeringEnglish.reset();
}

void Ut_Translations::missedCalls_data()
{
    QTest::addColumn<QString>("locale");
    QTest::addColumn<int>("count");
    QTest::addColumn<QString>("text");
    QTest::addColumn<QString>("group");

    QTest::newRow("en_US 1") << "en_US" << 1 << "1 missed call" << "Missed calls";
    QTest::newRow("en_US 2") << "en_US" << 2 << "2 missed calls" << "Missed calls";
    QTest::newRow("cs_CZ 1") << "cs_CZ" << 1 << QString::fromUtf8("1 zmeškaný hovor")
                             << QString::fromUtf8("Zmeškané hovory");
    QTest::newRow("cs_CZ 3") << "cs_CZ" << 3 << QString::fromUtf8("3 zmeškané hovory")
                             << QString::fromUtf8("Zmeškané hovory");
    QTest::newRow("cs_CZ 5") << "cs_CZ" << 5 << QString::fromUtf8("5 zmeškaných hovorů")
                             << QString::fromUtf8("Zmeškané hovory");
}

void Ut_Translations::missedCalls()
{
    QFETCH(QString, locale);
    QFETCH(int, count);
    QFETCH(QString, text);
    QFETCH(QString, group);

    load(locale);
    QCOMPARE(txt_qtn_call_missed(count), text);
    QCOMPARE(txt_qtn_msg_missed_calls_group, group);
}

QTEST_GUILESS_MAIN(Ut_Translations)

#include "ut_translations.moc"
