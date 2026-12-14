#include "UndoableCommand.h"
#include "SelectionManager.h"

UndoableCommand::UndoableCommand(std::unique_ptr<ICommand> wrappedCommand, EditorContext& context)
	: m_wrappedCommand(std::move(wrappedCommand))
	, m_context(context)
{
}

void UndoableCommand::Execute()
{
	if (m_wrappedCommand)
	{
		m_wrappedCommand->Execute();
	}
	m_context.GetHistory().SaveState(
		m_context.GetDrawing(),
		m_context.GetSelectionManager().GetSelectionSnapshot()
	);
}