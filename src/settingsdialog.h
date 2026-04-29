#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include "theme.h"
#include "lang.h"

class SettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit SettingsDialog(QWidget *parent = nullptr);

signals:
    void settingsApplied();

private slots:
    void onApply();

private:
    QComboBox   *cbTheme;
    QComboBox   *cbLang;
    QPushButton *btnApply;
    QPushButton *btnClose;
    Theme::ThemeType  m_origTheme;
    Lang::Language    m_origLang;
};

#endif
