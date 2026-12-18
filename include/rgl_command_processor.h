#ifndef RGL_COMMAND_PROCESSOR_H
#define RGL_COMMAND_PROCESSOR_H

#include <QObject>
#include <QString>
#include <QStringList>

class RActionList;

//! Executes actions by their commands (e.g. Geometry::Surface::MarkSurface).
class RCommandProcessor : public QObject
{

    Q_OBJECT

    public:

        enum class Result
        {
            //! Nothing to execute.
            Empty = 0,
            //! Action was executed.
            Executed,
            //! There is no action with such command.
            Unknown,
            //! Action is disabled.
            Unavailable
        };

    protected:

        //! List of actions.
        RActionList *actionList;

    public:

        //! Constructor.
        explicit RCommandProcessor(RActionList *actionList, QObject *parent = nullptr);

        //! Return list of all commands.
        QStringList findCommands() const;

        //! Return command without surrounding white space and leading prompt character.
        static QString normalize(const QString &command);

        //! Execute action with given command. Letter case is ignored.
        //! Returns after the action has finished, including dialogs it has opened.
        Result process(const QString &command);

        //! Return description of given result, empty if the command did not fail.
        static QString getErrorMessage(Result result, const QString &command);

};

#endif // RGL_COMMAND_PROCESSOR_H
