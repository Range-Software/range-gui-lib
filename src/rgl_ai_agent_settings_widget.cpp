#include "rgl_ai_agent_settings_widget.h"
#include <rai_agent_settings.h>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QSignalBlocker>

RAiAgentSettingsWidget::RAiAgentSettingsWidget(const RAgentSettings &agentSettings, QWidget *parent)
    : QWidget{parent}
{
    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout(mainLayout);

    QFormLayout *formLayout = new QFormLayout;
    mainLayout->addLayout(formLayout);

    QComboBox *presetCombo = new QComboBox;
    presetCombo->setToolTip(tr("Fill API type, URL and model for a well known model. The API key and other values are kept."));
    presetCombo->addItem(tr("Custom"),-1);
    const QList<RAgentSettings::Preset> &presets = RAgentSettings::getPresets();
    for (qsizetype i=0;i<presets.size();i++)
    {
        presetCombo->addItem(presets.at(i).provider + " - " + presets.at(i).name,int(i));
    }
    formLayout->addRow(tr("Model preset"),presetCombo);

    QHBoxLayout *typeLayout = new QHBoxLayout;
    formLayout->addRow(tr("API type"),typeLayout);

    QComboBox *typeCombo = new QComboBox;
    for (int i=0;i<int(RAgentSettings::Type::nTypes);i++)
    {
        typeCombo->addItem(RAgentSettings::typeToString(RAgentSettings::Type(i)),i);
    }
    typeLayout->addWidget(typeCombo);

    QPushButton *resetButton = new QPushButton(tr("Reset"));
    typeLayout->addWidget(resetButton);

    QLineEdit *apiKeyEdit = new QLineEdit;
    formLayout->addRow(tr("API key"),apiKeyEdit);

    QLineEdit *apiUrlEdit = new QLineEdit;
    formLayout->addRow(tr("URL"),apiUrlEdit);

    QLineEdit *modelEdit = new QLineEdit;
    formLayout->addRow(tr("Model"),modelEdit);

    QDoubleSpinBox *temperatureSpin = new QDoubleSpinBox;
    temperatureSpin->setRange(0.0,1.0);
    temperatureSpin->setSingleStep(0.1);
    formLayout->addRow(tr("Temperature"),temperatureSpin);

    QSpinBox *maxTokensSpin = new QSpinBox;
    maxTokensSpin->setRange(1000,1000000);
    formLayout->addRow(tr("Max tokens"),maxTokensSpin);

    QSpinBox *timeoutSpin = new QSpinBox;
    timeoutSpin->setRange(1,3600);
    timeoutSpin->setSuffix(" " + tr("seconds"));
    formLayout->addRow(tr("Timeout"),timeoutSpin);

    QSpinBox *retryCountSpin = new QSpinBox;
    retryCountSpin->setRange(1,10);
    formLayout->addRow(tr("Retries"),retryCountSpin);

    auto updatePresetCombo = [this,presetCombo]()
    {
        const QSignalBlocker blocker(presetCombo);
        presetCombo->setCurrentIndex(presetCombo->findData(this->settings.findPreset()));
    };

    auto setSettingsValues = [this,formLayout,updatePresetCombo,typeCombo,apiKeyEdit,apiUrlEdit,modelEdit,temperatureSpin,maxTokensSpin,timeoutSpin,retryCountSpin](const RAgentSettings &agentSettings)
    {
        this->settings = agentSettings;

        for (int i=0;i<int(RAgentSettings::Type::nTypes);i++)
        {
            if (RAgentSettings::Type(i) == agentSettings.getType())
            {
                typeCombo->setCurrentIndex(i);
            }
        }
        apiKeyEdit->setText(agentSettings.getApiKey());
        apiUrlEdit->setText(agentSettings.getApiUrl());
        modelEdit->setText(agentSettings.getModel());
        temperatureSpin->setValue(agentSettings.getTemperature());
        maxTokensSpin->setValue(agentSettings.getMaxTokens());
        timeoutSpin->setValue(agentSettings.getTimeout()/1000);
        retryCountSpin->setValue(agentSettings.getRetryCount());

        apiKeyEdit->setDisabled(agentSettings.getType() == RAgentSettings::Type::None);
        apiUrlEdit->setDisabled(agentSettings.getType() == RAgentSettings::Type::None);
        modelEdit->setDisabled(agentSettings.getType() == RAgentSettings::Type::None);
        temperatureSpin->setDisabled(agentSettings.getType() == RAgentSettings::Type::None);
        formLayout->setRowVisible(temperatureSpin,RAgentSettings::usesTemperature(agentSettings.getType()));
        maxTokensSpin->setDisabled(agentSettings.getType() == RAgentSettings::Type::None);
        timeoutSpin->setDisabled(agentSettings.getType() == RAgentSettings::Type::None);
        retryCountSpin->setDisabled(agentSettings.getType() == RAgentSettings::Type::None);

        updatePresetCombo();
    };

    setSettingsValues(this->settings);

    QObject::connect(this,&RAiAgentSettingsWidget::settigsAvailable,setSettingsValues);

    QObject::connect(resetButton,&QPushButton::clicked,[setSettingsValues,typeCombo]() {
        RAgentSettings::Type agentType = RAgentSettings::Type(typeCombo->currentData().toInt());
        setSettingsValues(RAgentSettings(agentType));
    });

    QObject::connect(presetCombo,&QComboBox::currentIndexChanged,[this,presetCombo,setSettingsValues](int index) {
        int presetIndex = presetCombo->itemData(index).toInt();
        if (presetIndex < 0)
        {
            return;
        }
        RAgentSettings agentSettings(this->settings);
        const RAgentSettings::Preset &preset = RAgentSettings::getPresets().at(presetIndex);
        agentSettings.applyPreset(preset);
        setSettingsValues(agentSettings);
        emit this->settigsChanged(this->settings);
        emit this->presetApplied(preset.name);
    });

    QObject::connect(typeCombo,&QComboBox::currentIndexChanged,[this,typeCombo,formLayout,temperatureSpin,updatePresetCombo](int index) {
        this->settings.setType(RAgentSettings::Type(typeCombo->itemData(index).toInt()));
        formLayout->setRowVisible(temperatureSpin,RAgentSettings::usesTemperature(this->settings.getType()));
        updatePresetCombo();
        emit this->settigsChanged(this->settings);
    });

    QObject::connect(apiKeyEdit,&QLineEdit::textChanged,[this](const QString &text) {
        this->settings.setApiKey(text);
        emit this->settigsChanged(this->settings);
    });

    QObject::connect(apiUrlEdit,&QLineEdit::textChanged,[this,updatePresetCombo](const QString &text) {
        this->settings.setApiUrl(text);
        updatePresetCombo();
        emit this->settigsChanged(this->settings);
    });

    QObject::connect(modelEdit,&QLineEdit::textChanged,[this,updatePresetCombo](const QString &text) {
        this->settings.setModel(text);
        updatePresetCombo();
        emit this->settigsChanged(this->settings);
    });

    QObject::connect(temperatureSpin,&QDoubleSpinBox::valueChanged,[this](double value) {
        this->settings.setTemperature(value);
        emit this->settigsChanged(this->settings);
    });

    QObject::connect(maxTokensSpin,&QSpinBox::valueChanged,[this](int value) {
        this->settings.setMaxTokens(value);
        emit this->settigsChanged(this->settings);
    });

    QObject::connect(timeoutSpin,&QSpinBox::valueChanged,[this](int value) {
        this->settings.setTimeout(value*1000);
        emit this->settigsChanged(this->settings);
    });

    QObject::connect(retryCountSpin,&QSpinBox::valueChanged,[this](int value) {
        this->settings.setRetryCount(value);
        emit this->settigsChanged(this->settings);
    });
}

void RAiAgentSettingsWidget::setSettings(const RAgentSettings &agentSettings)
{
    emit this->settigsAvailable(agentSettings);
}
