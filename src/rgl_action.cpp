#include <rbl_job_manager.h>
#include <rbl_tool_task.h>

#include "rgl_action.h"
#include "rgl_icon.h"

const QString RAction::classSeparator("::");

RAction::RAction(const Definition &actionDefinition, QObject *parent)
    : QAction{parent}
{
    this->separator = actionDefinition.separator;
    this->groupName = actionDefinition.groupName;
    this->name = actionDefinition.name;
    this->actionClass = actionDefinition.actionClass;
    this->command = actionDefinition.command;
    this->defaultShortCut = actionDefinition.shortCut;

    this->setSeparator(this->separator);

    if (!this->separator)
    {
        this->setText(actionDefinition.text);
        this->setToolTip(actionDefinition.description);
        this->setShortcut(actionDefinition.shortCut);
        if (!actionDefinition.icon.isEmpty())
        {
            this->setIcon(RIcon::fromFile(actionDefinition.icon));
            this->setIconVisibleInMenu(true);
        }
        this->setMenuRole(actionDefinition.menuRole);
        // Must be connected before the slot, which may not return until a dialog is closed.
        // Checkable action is toggled also from the code, only triggered signal means it was executed.
        QObject::connect(this, &RAction::triggered, this, &RAction::aboutToExecute);
        if (actionDefinition.checkable)
        {
            this->setCheckable(true);
            QObject::connect(this, &RAction::toggled, this, actionDefinition.toggleSlot);
        }
        else
        {
            QObject::connect(this, &RAction::triggered, this, actionDefinition.triggerSlot);
        }
    }
}

RAction *RAction::createSeparator(QObject *parent)
{
    return new RAction(RAction::definition(),parent);
}

RAction::Definition RAction::definition()
{
    return {
        true,
        QString(),
        QString(),
        QString(),
        QString(),
        QString(),
        QString(),
        QString(),
        QString(),
        false,
        nullptr,
        nullptr,
        QAction::NoRole
    };
}

RAction::Definition RAction::definition(const QString &groupName,
                                        const QString &name,
                                        const QString &actionClass,
                                        const QString &command,
                                        const QString &text,
                                        const QString &description,
                                        const QString &shortCut,
                                        const QString &icon,
                                        PointerToMemberTrigger triggerSlot,
                                        MenuRole menuRole)
{
    return {
        false,
        groupName,
        name,
        actionClass,
        command,
        text,
        description,
        shortCut,
        icon,
        false,
        triggerSlot,
        nullptr,
        menuRole
    };
}

RAction::Definition RAction::definition(const QString &groupName,
                                        const QString &name,
                                        const QString &actionClass,
                                        const QString &command,
                                        const QString &text,
                                        const QString &description,
                                        const QString &shortCut,
                                        const QString &icon,
                                        PointerToMemberToggle toggleSlot,
                                        MenuRole menuRole)
{
    return {
        false,
        groupName,
        name,
        actionClass,
        command,
        text,
        description,
        shortCut,
        icon,
        true,
        nullptr,
        toggleSlot,
        menuRole
    };
}

bool RAction::isSeparator() const
{
    return this->separator;
}

const QString &RAction::getGroupName() const
{
    return this->groupName;
}

const QString &RAction::getName() const
{
    return this->name;
}

const QString &RAction::getClass() const
{
    return this->actionClass;
}

const QString &RAction::getCommand() const
{
    return this->command;
}

QString RAction::getFullCommand() const
{
    return this->actionClass.isEmpty() ? this->command : this->actionClass + RAction::classSeparator + this->command;
}

const QString &RAction::getDefaultShortcut() const
{
    return this->defaultShortCut;
}

void RAction::executeToolAction(const RToolInput &toolInput)
{
    RToolTask *toolTask = new RToolTask(toolInput);
    RJobManager::getInstance().submit(toolTask);
}

void RAction::enable()
{
    this->setEnabled(true);
}

void RAction::disable()
{
    this->setDisabled(true);
}
