#ifndef RGL_AI_CHAT_WIDGET_H
#define RGL_AI_CHAT_WIDGET_H

#include <rai_agent_settings_manager.h>
#include <rgl_application_settings.h>

#include <QThread>

#include <functional>
#include <QWidget>

class QComboBox;
class QFormLayout;
class QLineEdit;
class QPushButton;
class RAgent;
class RTextBrowser;

class RAiChatWidget : public QWidget
{
    Q_OBJECT

    QThread *agentThread = nullptr;
    RAgentSettingsManager *agentSettingsManager = nullptr;
    RApplicationSettings *appSettings = nullptr;
    RTextBrowser *chatHistory = nullptr;
    QLineEdit *queryEdit = nullptr;
    QPushButton *queryButton = nullptr;
    bool waiting = false;
    QString queryPlaceholderText;
    //! Stop waiting for an answer to the last question.
    std::function<void()> stopWaiting;

    void onAgentSelected(const QString &name);

    //! Ask the user for permission to send data to the selected AI agent.
    bool requestDataSharingConsent();

protected:

    RAgent *agent = nullptr;
    QComboBox *aiAgentCombo = nullptr;
    QComboBox *languageCombo = nullptr;
    //! Layout holding the agent and language selection, applications may add rows of their own.
    QFormLayout *formLayout = nullptr;

    virtual QString buildPrompt(const QString &language) const = 0;
    void applyCurrentAgent();

    //! Describe the data sent to the AI service, shown when asking for permission to share it.
    virtual QString getSharedDataDescription() const;

    //! Return reason why a question cannot be asked now, or an empty string if it can.
    //! The reason is shown in the question field, which stays disabled until updateQueryState() is called with no reason.
    virtual QString getQueryBlockedReason() const;

    //! Enable or disable the question field according to getQueryBlockedReason().
    void updateQueryState();

    //! Clear the chat history and start a new conversation with the agent.
    void startNewChat();

Q_SIGNALS:

    void aiAgentNameChanged(const QString &name);
    void languageNameChanged(const QString &name);

public:

    //! Constructor.
    explicit RAiChatWidget(RAgentSettingsManager *aiAgentSettingsManager,
                           RApplicationSettings *applicationSettings,
                           const QString &initialAgent = QString(),
                           const QString &initialLanguage = QString(),
                           QWidget *parent = nullptr);

    //! Destructor.
    ~RAiChatWidget() override;

};

#endif // RGL_AI_CHAT_WIDGET_H
