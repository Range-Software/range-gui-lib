#include <QCompleter>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>

#include "rgl_command_line_widget.h"
#include "rgl_command_processor.h"

RCommandLineWidget::RCommandLineWidget(RActionList *actionList, QWidget *parent)
    : QWidget{parent}
    , commandProcessor{new RCommandProcessor(actionList,this)}
    , historyPosition{0}
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0,0,0,0);

    this->messageLabel = new QLabel;
    this->messageLabel->setTextFormat(Qt::PlainText);
    layout->addWidget(this->messageLabel);

    layout->addWidget(new QLabel(">"));

    this->lineEdit = new QLineEdit;
    this->lineEdit->setPlaceholderText(tr("Enter command"));
    this->lineEdit->setToolTip(tr("Execute an action by its command, for example %1. Use up and down keys to browse previous commands.").arg("File::OpenModel"));
    this->lineEdit->setMinimumWidth(this->lineEdit->fontMetrics().averageCharWidth() * 50);
    this->lineEdit->installEventFilter(this);
    layout->addWidget(this->lineEdit);

    QCompleter *completer = new QCompleter(this->commandProcessor->findCommands(),this);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setFilterMode(Qt::MatchContains);
    this->lineEdit->setCompleter(completer);

    // Queued, because completer writes the selected command to the line only after the key was processed.
    QObject::connect(this->lineEdit,&QLineEdit::returnPressed,this,&RCommandLineWidget::onReturnPressed,Qt::QueuedConnection);
    QObject::connect(this->lineEdit,&QLineEdit::textEdited,this->messageLabel,&QLabel::clear);
}

bool RCommandLineWidget::eventFilter(QObject *object, QEvent *event)
{
    if (object == this->lineEdit && event->type() == QEvent::KeyPress)
    {
        const int key = static_cast<QKeyEvent*>(event)->key();
        if (key == Qt::Key_Up)
        {
            this->showHistory(this->historyPosition - 1);
            return true;
        }
        if (key == Qt::Key_Down)
        {
            this->showHistory(this->historyPosition + 1);
            return true;
        }
    }
    return QWidget::eventFilter(object,event);
}

void RCommandLineWidget::showHistory(qsizetype position)
{
    if (position < 0 || position > this->history.size())
    {
        return;
    }
    this->historyPosition = position;
    this->lineEdit->setText(this->history.value(position));
    this->messageLabel->clear();
}

void RCommandLineWidget::onReturnPressed()
{
    const QString command = RCommandProcessor::normalize(this->lineEdit->text());
    if (command.isEmpty())
    {
        return;
    }

    if (this->history.isEmpty() || this->history.constLast() != command)
    {
        this->history.append(command);
    }
    this->historyPosition = this->history.size();
    this->messageLabel->clear();

    // Cleared before processing, which does not return until dialogs opened by the action are closed.
    this->lineEdit->clear();

    const RCommandProcessor::Result result = this->commandProcessor->process(command);
    const QString errorMessage = RCommandProcessor::getErrorMessage(result,command);
    if (!errorMessage.isEmpty())
    {
        // Keep the command, so that it can be corrected.
        this->lineEdit->setText(command);
        this->messageLabel->setText(errorMessage);
    }
}
