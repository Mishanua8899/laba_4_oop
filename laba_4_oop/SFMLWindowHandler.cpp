#include "SFMLWindowHandler.h"
#include "BinarySaveStrategy.h"
#include "Constants.h"
#include "TextSaveStrategy.h"
#include "BinaryLoadTemplateMethod.h"
#include "TextLoadTemplateMethod.h"
#include <optional>
#include <iostream>

SFMLWindowHandler::SFMLWindowHandler(int width, int height, const std::string& title)
	: m_window(sf::VideoMode({ static_cast<unsigned>(width), static_cast<unsigned>(height) }), title)
{
	m_window.setView(m_window.getDefaultView());
}

void SFMLWindowHandler::Run(CompositeDrawing& drawing, EditorContext& context, Toolbar& toolbar)
{
	context.GetHistory().SaveState(
		context.GetDrawing(),
		context.GetSelectionManager().GetSelectionSnapshot());

	while (m_window.isOpen())
	{
		ProcessEvents(context, toolbar);
		Render(drawing, context, toolbar);
	}
}

void SFMLWindowHandler::ProcessEvents(EditorContext& context, Toolbar& toolbar)
{

	toolbar.Update(m_window);

	while (const std::optional<sf::Event> event = m_window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_window.close();
		}

		if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
		{
			if (mousePressed->button == sf::Mouse::Button::Left)
			{
				CPoint clickPos = {
					static_cast<float>(mousePressed->position.x),
					static_cast<float>(mousePressed->position.y)
				};

				if (clickPos.y > Constants::CANVAS_BORDER_POINT_Y && clickPos.x > Constants::CANVAS_BORDER_POINT_X)
				{
					bool isShift = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);
					context.HandleMouseDown(clickPos, isShift);
				}
			}
		}

		if (const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>())
		{
			CPoint currentPos = {
				static_cast<float>(mouseMoved->position.x),
				static_cast<float>(mouseMoved->position.y)
			};
			context.HandleMouseMove(currentPos);
		}

		if (const auto* mouseReleased = event->getIf<sf::Event::MouseButtonReleased>())
		{
			if (mouseReleased->button == sf::Mouse::Button::Left)
			{
				context.HandleMouseUp();
			}
		}

		if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
		{
			bool isCtrl = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RControl);

			SelectionManager& selMgr = context.GetSelectionManager();
			try
			{
				if (isCtrl && keyPressed->code == sf::Keyboard::Key::S)
				{
					if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift))
					{
						BinarySaveStrategy{}.Save(context.GetDrawing(), "shapes.bin");
					}
					else
					{
						TextSaveStrategy{}.Save(context.GetDrawing(), "shapes.txt");
					}
				}
				if (isCtrl && keyPressed->code == sf::Keyboard::Key::O) {
					std::vector<std::unique_ptr<IShape>> restored;
					if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift))
						restored = BinaryLoadTemplateMethod{}.Load("shapes.bin");
					else
						restored = TextLoadTemplateMethod{}.Load("shapes.txt");
					selMgr.ClearSelectedShapes();
					context.GetDrawing().ReplaceShapes(std::move(restored));
					context.GetHistory().SaveState(context.GetDrawing(), selMgr.GetSelectionSnapshot());
				}
			}
			catch (const std::exception& e)
			{
				std::cerr << "Ошибка сохранения/загрузки: " << e.what() << '\n';
			}
			if (isCtrl && keyPressed->code == sf::Keyboard::Key::G)
			{
				selMgr.GroupSelected();
				context.GetHistory().SaveState(
					context.GetDrawing(),
					context.GetSelectionManager().GetSelectionSnapshot());
			}
			if (isCtrl && keyPressed->code == sf::Keyboard::Key::U)
			{
				selMgr.UngroupSelected();
				context.GetHistory().SaveState(
					context.GetDrawing(),
					context.GetSelectionManager().GetSelectionSnapshot());
			}

			if (isCtrl && keyPressed->code == sf::Keyboard::Key::Z)
			{
				if (context.GetHistory().CanUndo())
				{
					const Memento* memento = context.GetHistory().Undo(context.GetDrawing());
					if (memento)
					{
						selMgr.ApplySelectionSnapshot(memento->GetSelection());
					}
				}
			}

			if (isCtrl && keyPressed->code == sf::Keyboard::Key::Y)
			{
				if (context.GetHistory().CanRedo())
				{
					const Memento* memento = context.GetHistory().Redo(context.GetDrawing());
					if (memento)
					{
						selMgr.ApplySelectionSnapshot(memento->GetSelection());
					}
				}
			}
		}
	}
}

void SFMLWindowHandler::Render(CompositeDrawing& drawing, EditorContext& context, Toolbar& toolbar)
{
	m_window.clear(sf::Color::White);

	SelectionManager& selMgr = context.GetSelectionManager();
	m_renderer.Draw(drawing, m_window, selMgr);

	toolbar.Render(m_window);

	m_window.display();
}