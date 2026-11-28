#pragma once
#pragma once
#include "ICommand.h"
#include "EditorContext.h"

class UndoableCommand : public ICommand {
public:
    UndoableCommand(std::unique_ptr<ICommand> wrappedCommand, EditorContext& context);
    void Execute() override;
private:
    std::unique_ptr<ICommand> m_wrappedCommand;
    EditorContext& m_context;
};