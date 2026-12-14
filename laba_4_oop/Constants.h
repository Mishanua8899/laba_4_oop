#pragma once
#include <string>

namespace Constants {
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600; 

    constexpr float CANVAS_BORDER_POINT_X = 250.f;
    constexpr float CANVAS_BORDER_POINT_Y = 75.f;

    constexpr float CANVAS_BORDER_SIZE_X = 500.f;
    constexpr float CANVAS_BORDER_SIZE_Y = 500.f;

    constexpr float BUTTON_SIZE = 50.f;
    constexpr double TOOLBAR_HEIGHT = 200.0;
    constexpr int COUNT_OF_COLOR_BYTES = 6;
    constexpr double PI = 3.14;

    constexpr float RAD_TO_DEG = 180.0f / PI;

    constexpr const char* FONT_PATH = "fonts/JetBrainsMono-Regular.ttf";
    constexpr const char* DRAG_DROP_TEXTURE_PATH = "textures/DragAndDropModeTexture.jpg";
    constexpr const char* FILL_TEXTURE_PATH = "textures/fillModeTexture.jpg";
    constexpr const char* DRAW_CIRCLE_TEXTURE_PATH = "textures/DrawCircle.jpg";
    constexpr const char* DRAW_RECTANGLE_TEXTURE_PATH = "textures/DrawRectangle.jpg";
    constexpr const char* DRAW_LINE_TEXTURE_PATH = "textures/DrawLine.jpg";
    constexpr const char* DRAW_TRIANGLE_TEXTURE_PATH = "textures/DrawTriangle.jpg";

    const std::string OUT_OF_RANGE_MESSAGE = "Index out of bounds in GetShape";
    const std::string WINDOW_NAME = "Shapes Viewer";
    const std::string OUT_OF_RANGE_MESSAGE_DRAWING = "Index out of bounds in GetShape";
    constexpr  std::string TYPE_LINE = "line";
    constexpr  std::string TYPE_TRIANGLE = "triangle";
    constexpr  std::string TYPE_CIRCLE = "circle";
    constexpr  std::string TYPE_COMPOSITE = "composite";
    constexpr  std::string TYPE_RECTANGLE = "rectangle";
    const std::string POINT_POS = " left top ";
    const std::string START_POINT = "start";
    const std::string END_POINT = "end";
    const std::string MAX_AREA = "Max Area Shape: ";
    const std::string MAX_PERIMETR = "Max Perimetr Shape: ";
    const std::string AREA_INFO = ", area=";
    const std::string PERIMETR_INFO = ", perimeter=";
    const std::string WIDTH_INFO = ", width=";
    const std::string HEIGHT_INFO = ", height=";
    const std::string OUTLINECOLOR_INFO = ", outlineColor=#";
    const std::string FILLCOLOR_INFO = ", fillColor=#";
    const std::string VERTICES = "vertices";
    const std::string COMPOSITE_SHAPE_INFO = "Composite Shape (";
    const std::string COMPOSITE_SHAPE_ITEMS = " items)";

    const int HALFBITES_COUNT = 6;
    constexpr int RGBMask = 0xFFFFFF;
    const int ALPHA_SHIFT = 8;
    const int ALPHA_SHIFT_MASK = 0x000000FF;
    const uint32_t RED_WITH_ALPHA_SHIFT = 0x00FF0000;
    const uint32_t GREEN_WITH_ALPHA_SHIFT = 0x0000FF00;
    const uint32_t BLUE_WITH_ALPHA_SHIFT = 0x000000FF;


    const int FONT_SIZE = 12;
    const float TEXT_START_POS_X = 10.f;

    const float BUTTON_Y_OFFSET = 25.f; 

    const float ROW_1_Y = 10.f;  
    const float ROW_2_Y = 90.f;   
    const float ROW_3_Y = 170.f; 
    const float ROW_4_Y = 250.f;  
    const float ROW_5_Y = 330.f;  

    const float POS_X_1 = 10.f;
    const float POS_X_2 = 70.f;
    const float POS_X_3 = 130.f;
    const float POS_X_4 = 190.f;

    constexpr size_t MAX_STATES_IN_HISTORY = 30;
    constexpr size_t MAX_SHAPES_IN_FILE = 100000;

    constexpr char MAGIC[] = "SHAPES1";

    constexpr const char* ERROR_MESSAGE_PARSE = "ERROR: cannot parse this line";
    constexpr const char* ERROR_MESSAGE_PARAMS = "ERROR: incorrect number of parameters";
    constexpr const char* ERROR_MESSAGE_PARSE_COLOR = "hex color must be described in 6 symbols";

    constexpr const char* ERROR_OPEN_FILE = "Не удалось открыть файл: ";
    constexpr const char* ERROR_OPEN_FILE_FOR_WRITE = "Не удалось открыть файл для записи: ";
    constexpr const char* ERROR_BINARY_INVALID = "Неверный или повреждённый бинарный файл";
    constexpr const char* ERROR_BINARY_TRUNCATED = "Бинарный файл обрезан";
    constexpr const char* ERROR_BINARY_WRITE = "Ошибка записи бинарного файла";
    constexpr const char* ERROR_TEXT_INVALID_FORMAT = "Неверный формат текстового файла";
    constexpr const char* ERROR_TEXT_WRITE = "Ошибка записи текстового файла";
    constexpr const char* ERROR_INVALID_NESTED_SHAPES_COUNT = "Некорректное количество вложенных фигур";
    constexpr const char* ERROR_CORRUPTED_SHAPES_FILE = "Повреждён файл фигур";
    constexpr const char* ERROR_UNKNOWN_SHAPE_TYPE = "Неизвестный тип фигуры: ";
    constexpr const char* ERROR_UNKNOWN_SHAPE_TYPE_ON_SAVE = "Неизвестный тип фигуры при сохранени";

    constexpr const char* ERROR_INVALID_SHAPES_COUNT = "Некорректный файл: число фигур";
    constexpr const char* ERROR_INCOMPLETE_FILE = "Файл повреждён или содержит неполные данные";
    constexpr const char* ERROR_UNEXPECTED_END_OF_FILE = "Неожиданный конец файла";
    constexpr const char* ERROR_RESTORE_SHAPE_PARAMS = "Не удалось восстановить параметры фигуры";

}