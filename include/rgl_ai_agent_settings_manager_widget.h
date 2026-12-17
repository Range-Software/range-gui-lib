#ifndef RGL_AI_AGENT_SETTINGS_MANAGER_WIDGET_H
#define RGL_AI_AGENT_SETTINGS_MANAGER_WIDGET_H

#include <rai_agent_settings_manager.h>

#include <QWidget>
#include <QSet>

class RAiAgentSettingsManagerWidget : public QWidget
{

    Q_OBJECT

    protected:

        QString selectedName;
        //! Agents added while this widget exists and not renamed by the user.
        //! Choosing a model preset names them after the model.
        QSet<QString> presetNamedAgents;

    public:

        //! Constructor.
        explicit RAiAgentSettingsManagerWidget(RAgentSettingsManager *aiAgentSettingsManager, QWidget *parent = nullptr);

};

#endif // RGL_AI_AGENT_SETTINGS_MANAGER_WIDGET_H
