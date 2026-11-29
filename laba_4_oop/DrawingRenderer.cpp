#include "DrawingRenderer.h"
#include "Application.h"
#include "Constants.h"
#include "Drawing.h"
#include "IShapeAdapter.h"
#include "SFMLCircleAdapter.h"
#include "SFMLLineAdapter.h"
#include "SFMLRectangleAdapter.h"
#include "SFMLTriangleAdapter.h"
#include "SelectionManager.h"
#include <memory>

/* константы в отдельный файл вынести, RenderWindow не должен быть в main(handler сделать), инфу всю о фигурах MaxArea, MaxPerimeter, PrintMaxShapesInfo, GenerateShapesInfoFile, TryGetShape(наверное в отдельный класс-обработчик) вынести в класс по типу ShapeParser */

void DrawingRenderer::Draw(const CompositeDrawing& drawing, sf::RenderTarget& target, SelectionManager& selectionMgr)
{
	DrawCanvasBorder(target);

	for (size_t i = 0; i < drawing.GetCountShapes(); ++i)
	{
		DrawShape(*drawing.GetShape(i), target);
	}

	DrawSelectionBox(target, selectionMgr);
}

void DrawingRenderer::DrawShape(const IShape& shape, sf::RenderTarget& target)
{
	auto adapter = shape.CreateAdapter();
	adapter->SyncWith(shape);
	target.draw(adapter->GetSFMLShape());
}

void DrawingRenderer::DrawSelectionBox(sf::RenderTarget& target, SelectionManager& selectionMgr)
{
	if (selectionMgr.GetSelectedShapes().empty())
		return;

	for (const auto& bounds : selectionMgr.GetSelectionBoxes())
	{
		sf::RectangleShape frame(sf::Vector2f(bounds.size.x, bounds.size.y));
		frame.setPosition(sf::Vector2f(bounds.position.x, bounds.position.y));
		frame.setFillColor(sf::Color::Transparent);
		frame.setOutlineColor(sf::Color::Blue);
		frame.setOutlineThickness(2.f);
		target.draw(frame);
	}
}

void DrawingRenderer::DrawCanvasBorder(sf::RenderTarget& target)
{
	sf::Vector2f canvasPos(Constants::CANVAS_BORDER_POINT_X, Constants::CANVAS_BORDER_POINT_Y);
	sf::Vector2f canvasSize(Constants::CANVAS_BORDER_SIZE_X, Constants::CANVAS_BORDER_SIZE_Y);

	sf::RectangleShape border(canvasSize);
	border.setPosition(canvasPos);
	border.setFillColor(sf::Color::Transparent);
	border.setOutlineColor(sf::Color::Black);
	border.setOutlineThickness(2.f);

	Application::GetInstance().GetEditorContext().GetSelectionManager().SetCanvasBounds(sf::FloatRect(canvasPos, canvasSize));

	target.draw(border);
}
