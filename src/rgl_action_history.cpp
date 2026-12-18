#include <QDateTime>
#include <QFile>
#include <QTextStream>

#include <rbl_logger.h>

#include "rgl_action.h"
#include "rgl_action_history.h"

RActionHistory::RActionHistory(const QString &fileName, QObject *parent)
    : QObject{parent}
    , fileName{fileName}
{
}

void RActionHistory::record(const RAction *action)
{
    // File is closed after every record, so nothing is lost if the action crashes the application.
    QFile file(this->fileName);
    if (!file.open(QIODevice::Append | QIODevice::Text))
    {
        RLogger::warning("Failed to open the history file \'%s\'. ERROR: %s\n",
                         this->fileName.toUtf8().constData(),
                         file.errorString().toUtf8().constData());
        return;
    }
    QTextStream stream(&file);
    stream << QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss") << " " << action->getFullCommand() << "\n";
}
