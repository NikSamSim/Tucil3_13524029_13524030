#pragma once
#include "Board.hpp"
#include <raylib.h>
#include <map>
#include <string>
#include <vector>

class GUI {
private:
    // VARIABEL KANVAS VIRTUAL 16:9
    const float VIRTUAL_WIDTH = 1920.0f;
    const float VIRTUAL_HEIGHT = 1080.0f;
    RenderTexture2D target; 

    // TEKSTUR
    Texture2D backTexture;
    Texture2D baseTexture; 
    Texture2D uploadButtonTexture;
    Texture2D loadButtonTexture;
    std::map<char, Texture2D> textures; 
    
    // ANIMASI
    Image animApi;         
    int animApiFrames;     

    Image animPortal;         
    int animPortalFrames;     

    std::string rowsInput = "";
    std::string colsInput = "";
    std::string gridInput = "";
    std::string costInput = "";
    std::string errorMessage = "";
    size_t rowsCursor = 0;
    size_t colsCursor = 0;
    size_t gridCursor = 0;
    size_t costCursor = 0;
    
    int activeField = 0;
    int framesCounter = 0; 
    int scrollbarDragField = 0;
    bool scrollbarDragHorizontal = false;
    float scrollbarDragOffset = 0.0f;

    float rowsScrollX = 0;
    float rowsScrollY = 0;
    float colsScrollX = 0;
    float colsScrollY = 0;
    float gridScrollX = 0, gridScrollY = 0;
    float costScrollX = 0, costScrollY = 0;

    Rectangle rowsRect = { 1198, 113, 78, 43 };
    Rectangle colsRect = { 1395, 113, 78, 43 };
    Rectangle gridRect = { 1105, 197, 365, 120 };
    Rectangle costRect = { 1105, 367, 365, 120 };
    Rectangle uploadButtonRect = { 1105, 495, 365, 67 };
    Rectangle loadButtonRect = { 1105, 560, 365, 67 };

    std::vector<std::string> splitLines(const std::string& text) const;
    std::string* inputForField(int field);
    size_t* cursorForField(int field);
    Rectangle rectForField(int field) const;
    bool isMultilineField(int field) const;
    Rectangle getTextViewport(Rectangle rect, bool multiline) const;
    Rectangle getHorizontalScrollbar(Rectangle rect, bool multiline) const;
    Rectangle getVerticalScrollbar(Rectangle rect) const;
    Rectangle getHorizontalThumb(Rectangle rect, const std::string& text, int fontSize, bool multiline, float scrollX) const;
    Rectangle getVerticalThumb(Rectangle rect, const std::string& text, int fontSize, float scrollY) const;
    float measureMaxLineWidth(const std::string& text, int fontSize) const;
    float getMaxScrollX(Rectangle rect, const std::string& text, int fontSize, bool multiline) const;
    float getMaxScrollY(Rectangle rect, const std::string& text, int fontSize) const;
    void clampScroll(Rectangle rect, const std::string& text, int fontSize, bool multiline, float& scrollX, float& scrollY) const;
    void keepCaretVisible(Rectangle rect, const std::string& text, size_t cursor, int fontSize, bool multiline, float& scrollX, float& scrollY) const;
    size_t getCursorFromPoint(Rectangle rect, const std::string& text, int fontSize, bool multiline, float scrollX, float scrollY, Vector2 point) const;
    void moveCursorVertical(const std::string& text, size_t& cursor, int direction) const;
    void drawScrollbars(Rectangle rect, const std::string& text, int fontSize, bool active, bool multiline, float scrollX, float scrollY);
    void drawInputBox(Rectangle rect, const std::string& text, const char* placeholder, bool active, bool multiline, float& scrollX, float& scrollY, size_t cursor);
    void drawButton(Texture2D texture, Rectangle rect, bool hovered);
    void drawErrorMessage();
    void appendTextToActiveField(const std::string& text);
    void setManualInput(int rows, int cols, const std::string& gridText, const std::string& costText);
    bool tryParseManualInput(Board& board);
    void handleUploadTextFile();

public:
    GUI();
    ~GUI();

    void init();
    void loadAssets();
    void drawBoard(Board& board);
    bool windowShouldClose();
    void beginDrawing();
    void endDrawing();
    void handleInputs(Board& board);
};
