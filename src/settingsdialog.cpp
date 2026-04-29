#include "settingsdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFrame>
#include <QTimer>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
{
    m_origTheme = Theme::instance().current();
    m_origLang  = Lang::instance().language();

    setWindowTitle(TR("Podešavanja", "Settings"));
    setFixedSize(440, 400);
    setModal(true);

    QVBoxLayout *main = new QVBoxLayout(this);
    main->setSpacing(14);
    main->setContentsMargins(24, 20, 24, 18);

    // Naslov
    QLabel *lblTitle = new QLabel(TR("⚙  Podešavanja programa", "⚙  Program Settings"));
    lblTitle->setStyleSheet("font-size:16px; font-weight:800; color:#60a5fa;");
    main->addWidget(lblTitle);

    QFrame *sep = new QFrame();
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("background:#2563eb; border:none; max-height:2px;");
    main->addWidget(sep);

    // ── Tema ───────────────────────────────────────────────
    QGroupBox *grpTheme = new QGroupBox(TR("Izgled / Tema", "Appearance / Theme"));
    QVBoxLayout *thL = new QVBoxLayout(grpTheme);

    cbTheme = new QComboBox();
    cbTheme->addItem("🌑  " + TR("Tamna (Dark)", "Dark"));
    cbTheme->addItem("☀️  " + TR("Svijetla (Light)", "Light"));
    cbTheme->addItem("🎬  " + TR("Cinema (Zlatna)", "Cinema (Gold)"));
    cbTheme->addItem("🔷  " + TR("Plava čelik (Blue Steel)", "Blue Steel"));
    cbTheme->setCurrentIndex((int)Theme::instance().current());
    cbTheme->setMinimumHeight(36);

    QLabel *lblThemeInfo = new QLabel(TR(
        "Kliknite Primijeni da se promjena primijeni bez ponovnog pokretanja.",
        "Click Apply to apply changes without restarting."));
    lblThemeInfo->setStyleSheet("color:#4a5e85; font-size:11px; font-style:italic;");
    lblThemeInfo->setWordWrap(true);

    thL->addWidget(cbTheme);
    thL->addWidget(lblThemeInfo);
    main->addWidget(grpTheme);

    // ── Jezik ───────────────────────────────────────────────
    QGroupBox *grpLang = new QGroupBox(TR("Jezik / Language", "Language / Jezik"));
    QVBoxLayout *lgL = new QVBoxLayout(grpLang);

    cbLang = new QComboBox();
    cbLang->addItem("🇧🇦  Srpski");
    cbLang->addItem("🇬🇧  English");
    cbLang->setCurrentIndex(Lang::instance().isEN() ? 1 : 0);
    cbLang->setMinimumHeight(36);

    QLabel *lblLangInfo = new QLabel(TR(
        "Kliknite Primijeni da se jezik promijeni bez ponovnog pokretanja.",
        "Click Apply to change language without restarting."));
    lblLangInfo->setStyleSheet("color:#4a5e85; font-size:11px; font-style:italic;");
    lblLangInfo->setWordWrap(true);

    lgL->addWidget(cbLang);
    lgL->addWidget(lblLangInfo);
    main->addWidget(grpLang);

    main->addStretch();

    QFrame *sep2 = new QFrame();
    sep2->setFrameShape(QFrame::HLine);
    sep2->setStyleSheet("background:#1e2535; border:none; max-height:1px;");
    main->addWidget(sep2);

    // Dugmad
    QHBoxLayout *btnL = new QHBoxLayout();
    btnClose = new QPushButton(TR("Zatvori", "Close"));
    btnApply = new QPushButton(TR("✔  Primijeni", "✔  Apply"));
    btnApply->setObjectName("btnDodaj");
    btnApply->setMinimumWidth(130);
    btnApply->setMinimumHeight(38);
    btnL->addWidget(btnClose);
    btnL->addStretch();
    btnL->addWidget(btnApply);
    main->addLayout(btnL);

    connect(btnApply, &QPushButton::clicked, this, &SettingsDialog::onApply);
    connect(btnClose, &QPushButton::clicked, this, &QDialog::accept);
}

void SettingsDialog::onApply() {
    // 1. Spremi novu temu i jezik
    Theme::ThemeType newTheme = (Theme::ThemeType)cbTheme->currentIndex();
    Lang::Language   newLang  = (cbLang->currentIndex() == 1) ? Lang::EN : Lang::SR;

    // 2. Sačuvaj u settings
    {
        QSettings s("KCBar", "Valter");
        s.setValue("UI/Theme",    (int)newTheme);
        s.setValue("UI/Language", newLang == Lang::EN ? "en" : "sr");
        s.sync();
    }
    Theme::instance().m_theme = newTheme;
    Lang::instance().setLanguage(newLang);

    // 3. Zatvori dijalog PRVO — onda tek primijeni stylesheet i osvježi UI
    //    Ovo sprječava crash jer ne mjenjamo stylesheet dok je dijalog aktivan
    accept();

    // 4. Primijeni stylesheet odloženo (nakon što se dijalog zatvori)
    QTimer::singleShot(50, [newTheme]() {
        Theme::instance().apply();
    });

    // 5. Signal za osvježavanje main window-a
    emit settingsApplied();
}
