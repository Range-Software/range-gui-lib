#ifndef RGL_ACTION_HISTORY_H
#define RGL_ACTION_HISTORY_H

#include <QObject>
#include <QString>

class RAction;

//! Appends commands of executed actions to the history file.
class RActionHistory : public QObject
{

    Q_OBJECT

    protected:

        //! History file name.
        QString fileName;

    public:

        //! Constructor.
        explicit RActionHistory(const QString &fileName, QObject *parent = nullptr);

    public slots:

        //! Append time and command of given action to the history file.
        void record(const RAction *action);

};

#endif // RGL_ACTION_HISTORY_H
