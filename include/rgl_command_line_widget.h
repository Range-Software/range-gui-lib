#ifndef RGL_COMMAND_LINE_WIDGET_H
#define RGL_COMMAND_LINE_WIDGET_H

#include <QStringList>
#include <QWidget>

class QLabel;
class QLineEdit;
class RActionList;
class RCommandProcessor;

//! Command line executing actions by their commands.
class RCommandLineWidget : public QWidget
{

    Q_OBJECT

    protected:

        //! Command processor.
        RCommandProcessor *commandProcessor;
        //! Line with the command.
        QLineEdit *lineEdit;
        //! Label with the reason why the last command was not executed.
        QLabel *messageLabel;
        //! Commands entered before, the last one at the end.
        QStringList history;
        //! Position in the history, equal to its size when a new command is edited.
        qsizetype historyPosition;

    public:

        //! Constructor.
        explicit RCommandLineWidget(RActionList *actionList, QWidget *parent = nullptr);

    protected:

        //! Browse entered commands with up and down keys.
        bool eventFilter(QObject *object, QEvent *event) override;

    private:

        //! Show command from the history.
        void showHistory(qsizetype position);

    private slots:

        //! Process entered command.
        void onReturnPressed();

};

#endif // RGL_COMMAND_LINE_WIDGET_H
