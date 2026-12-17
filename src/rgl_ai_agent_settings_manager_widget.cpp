#include "rgl_ai_agent_settings_manager_widget.h"
#include "rgl_ai_agent_settings_list_widget.h"
#include "rgl_ai_agent_settings_widget.h"

#include <QVBoxLayout>
#include <QSplitter>

RAiAgentSettingsManagerWidget::RAiAgentSettingsManagerWidget(RAgentSettingsManager *aiAgentSettingsManager, QWidget *parent)
    : QWidget{parent}
{
    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout(mainLayout);

    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    mainLayout->addWidget(splitter);

    RAiAgentSettingsListWidget *listWidget = new RAiAgentSettingsListWidget(aiAgentSettingsManager);
    splitter->addWidget(listWidget);

    RAiAgentSettingsWidget *settingsWidget = new RAiAgentSettingsWidget(aiAgentSettingsManager->findSettings(this->selectedName));
    settingsWidget->setDisabled(this->selectedName.isEmpty());
    splitter->addWidget(settingsWidget);

    QObject::connect(listWidget,&RAiAgentSettingsListWidget::selectionChanged,[this,aiAgentSettingsManager,settingsWidget](QStringList selectedNames) {
        settingsWidget->setDisabled(selectedNames.empty());
        if (!selectedNames.empty())
        {
            this->selectedName = selectedNames.at(0);
            settingsWidget->setSettings(aiAgentSettingsManager->findSettings(this->selectedName));
        }
    });

    QObject::connect(aiAgentSettingsManager,&RAgentSettingsManager::settingsAdded,this,[this](const QString &name) {
        this->presetNamedAgents.insert(name);
    });

    QObject::connect(aiAgentSettingsManager,&RAgentSettingsManager::settingsRenamed,this,[this](const QString &oldName, const QString &) {
        // Renamed by the user: keep the name from now on.
        this->presetNamedAgents.remove(oldName);
    });

    QObject::connect(aiAgentSettingsManager,&RAgentSettingsManager::settingsRemoved,this,[this](const QString &name) {
        this->presetNamedAgents.remove(name);
    });

    QObject::connect(settingsWidget,&RAiAgentSettingsWidget::presetApplied,this,[this,aiAgentSettingsManager](const QString &presetName) {
        if (this->selectedName.isEmpty() || !this->presetNamedAgents.contains(this->selectedName) || this->selectedName == presetName)
        {
            return;
        }
        QString newName = presetName;
        for (uint n=2;newName != this->selectedName && aiAgentSettingsManager->containsName(newName);n++)
        {
            newName = QString("%1 %2").arg(presetName).arg(n);
        }
        if (newName == this->selectedName)
        {
            return;
        }
        QString oldName = this->selectedName;
        this->selectedName = newName;
        aiAgentSettingsManager->renameSettings(oldName,newName);
        this->presetNamedAgents.insert(newName);
    });

    QObject::connect(settingsWidget,&RAiAgentSettingsWidget::settigsChanged,[this,aiAgentSettingsManager,settingsWidget](const RAgentSettings &agentSettings) {
        if (!selectedName.isEmpty())
        {
            aiAgentSettingsManager->insertSettings(this->selectedName,agentSettings);
        }
    });
}
