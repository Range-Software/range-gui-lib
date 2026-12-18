#include <rbl_logger.h>

#include "rgl_action_list.h"
#include "rgl_command_processor.h"

RCommandProcessor::RCommandProcessor(RActionList *actionList, QObject *parent)
    : QObject{parent}
    , actionList{actionList}
{
}

QStringList RCommandProcessor::findCommands() const
{
    return this->actionList->findFullCommands();
}

QString RCommandProcessor::normalize(const QString &command)
{
    QString normalized = command.trimmed();
    if (normalized.startsWith('>'))
    {
        normalized = normalized.mid(1).trimmed();
    }
    return normalized;
}

RCommandProcessor::Result RCommandProcessor::process(const QString &command)
{
    const QString normalized = RCommandProcessor::normalize(command);
    if (normalized.isEmpty())
    {
        return Result::Empty;
    }

    Result result = Result::Executed;
    RAction *action = this->actionList->findAction(normalized);
    if (!action)
    {
        result = Result::Unknown;
    }
    else if (!action->isEnabled())
    {
        result = Result::Unavailable;
    }

    if (result != Result::Executed)
    {
        RLogger::warning("%s\n",RCommandProcessor::getErrorMessage(result,normalized).toUtf8().constData());
        return result;
    }

    action->trigger();
    return result;
}

QString RCommandProcessor::getErrorMessage(Result result, const QString &command)
{
    switch (result)
    {
        case Result::Unknown:
            return tr("Unknown command: %1").arg(command);
        case Result::Unavailable:
            return tr("Command is not available now: %1").arg(command);
        default:
            return QString();
    }
}
