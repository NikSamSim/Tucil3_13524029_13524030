#include "../headers/GUI.hpp"
#include <cctype>
#include <iostream>

GUI::GUI(int tileSize) : 
    tileSize(tileSize),
    animApiFrames(0), currentApiFrame(0), frameCounter(0), frameDelay(8),
    animPortalFrames(0), currentPortalFrame(0), portalFrameCounter(0), portalFrameDelay(8)
{}

GUI::~GUI() {
    UnloadTexture(baseTexture);
    UnloadTexture(backTexture);
    for (auto const& [key, texture] : textures) {
        UnloadTexture(texture);
    }
    UnloadImage(animApi);
    UnloadImage(animPortal);
    UnloadRenderTexture(target);
    CloseWindow();
}

void GUI::init(int rows, int cols) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT); 
    InitWindow(1280, 720, "Ice Sliding Puzzle Solver"); 
    SetWindowMinSize(640, 360); 
    target = LoadRenderTexture(VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);
}

void GUI::loadAssets() {
    baseTexture = LoadTexture("assets/es.png");
    backTexture = LoadTexture("assets/back.jpg");
    
    textures['X'] = LoadTexture("assets/batu.png");
    textures['Z'] = LoadTexture("assets/aktor_normal.png");
    
    // Load aset api, portal, angka (Jangan lupa)
    
    animApiFrames = 0;
    animApi = LoadImageAnim("assets/api.gif", &animApiFrames);
    if (animApiFrames > 0) textures['L'] = LoadTextureFromImage(animApi);
    
    animPortalFrames = 0;
    animPortal = LoadImageAnim("assets/portal.gif", &animPortalFrames);
    
    if (animPortalFrames > 0) {
        textures['O'] = LoadTextureFromImage(animPortal);
    } else {
        std::cerr << "WARNING: File portal.gif gagal! Memuat cadangan portal.png...\n";
        textures['O'] = LoadTexture("assets/portal.png"); 
    }
    
    for (int i = 0; i <= 9; i++) {
        std::string path = "assets/numbers/" + std::to_string(i) + ".png";
        textures['0' + i] = LoadTexture(path.c_str());
    }
}

void GUI::drawBoard(const Board& board) {
    handleInputs();

    BeginTextureMode(target);
    ClearBackground(BLACK);

    DrawTexturePro(backTexture, {0,0,(float)backTexture.width, (float)backTexture.height}, 
                   {0,0, VIRTUAL_WIDTH, VIRTUAL_HEIGHT}, {0,0}, 0.0f, WHITE);

    // Gambar Kotak Input Manual
    drawInputBox(rowsRect, rowsInput, "", activeField == 1, false, rowsScrollX, rowsScrollY, rowsCursor);
    drawInputBox(colsRect, colsInput, "", activeField == 2, false, colsScrollX, colsScrollY, colsCursor);
    drawInputBox(gridRect, gridInput, "", activeField == 3, true, gridScrollX, gridScrollY, gridCursor);
    drawInputBox(costRect, costInput, "", activeField == 4, true, costScrollX, costScrollY, costCursor);

    if (board.rows > 0 && board.cols > 0 && !board.grid.empty()) {
        // Bounding Box Map
        float boxX = 65.0f;       
        float boxY = 65.0f;       
        float boxSize = 950.0f;   

        float tileW = boxSize / board.cols;
        float tileH = boxSize / board.rows;
        float dynamicTileSize = (tileW < tileH) ? tileW : tileH;

        float mapWidth = board.cols * dynamicTileSize;
        float mapHeight = board.rows * dynamicTileSize;
        float mapStartX = boxX + (boxSize - mapWidth) / 2.0f;   
        float mapStartY = boxY + (boxSize - mapHeight) / 2.0f;

        // Gambar Map ke Kanvas
        for (size_t i = 0; i < board.grid.size(); i++) {
            for (size_t j = 0; j < board.grid[i].size(); j++) {
                float posX = mapStartX + (j * dynamicTileSize);
                float posY = mapStartY + (i * dynamicTileSize);
                Rectangle destRect = { posX, posY, dynamicTileSize, dynamicTileSize };
                
                DrawTexturePro(baseTexture, {0,0,(float)baseTexture.width, (float)baseTexture.height}, 
                               destRect, {0,0}, 0.0f, WHITE);
                
                char tile = board.grid[i][j];
                if (tile != '*' && textures.count(tile)) {
                    DrawTexturePro(textures[tile], {0,0,(float)textures[tile].width, (float)textures[tile].height}, 
                                   destRect, {0,0}, 0.0f, WHITE);
                }
            }
        }
    }
    
    EndTextureMode(); 

    // KANVAS KE LAYAR WINDOWS 
    float scale = std::min(GetScreenWidth() / VIRTUAL_WIDTH, GetScreenHeight() / VIRTUAL_HEIGHT);
    Rectangle sourceRect = { 0.0f, 0.0f, (float)target.texture.width, -(float)target.texture.height };
    Rectangle destRect = { 
        (GetScreenWidth() - (VIRTUAL_WIDTH * scale)) * 0.5f,
        (GetScreenHeight() - (VIRTUAL_HEIGHT * scale)) * 0.5f,
        VIRTUAL_WIDTH * scale, 
        VIRTUAL_HEIGHT * scale 
    };

    ClearBackground(BLACK); 
    DrawTexturePro(target.texture, sourceRect, destRect, {0,0}, 0.0f, WHITE);
}

bool GUI::windowShouldClose() {
    return WindowShouldClose();
}

void GUI::beginDrawing() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
}

void GUI::endDrawing() {
    EndDrawing();
}

std::vector<std::string> GUI::splitLines(const std::string& text) const {
    std::vector<std::string> lines(1);

    for (char c : text) {
        if (c == '\r') {
            continue;
        }

        if (c == '\n') {
            lines.push_back("");
        } else {
            lines.back() += c;
        }
    }

    return lines;
}

std::string* GUI::inputForField(int field) {
    if (field == 1) return &rowsInput;
    if (field == 2) return &colsInput;
    if (field == 3) return &gridInput;
    if (field == 4) return &costInput;
    return nullptr;
}

size_t* GUI::cursorForField(int field) {
    if (field == 1) return &rowsCursor;
    if (field == 2) return &colsCursor;
    if (field == 3) return &gridCursor;
    if (field == 4) return &costCursor;
    return nullptr;
}

Rectangle GUI::rectForField(int field) const {
    if (field == 1) return rowsRect;
    if (field == 2) return colsRect;
    if (field == 3) return gridRect;
    if (field == 4) return costRect;
    return { 0, 0, 0, 0 };
}

bool GUI::isMultilineField(int field) const {
    return field == 3 || field == 4;
}

Rectangle GUI::getTextViewport(Rectangle rect, bool multiline) const {
    const float sidePadding = 10.0f;
    const float topPadding = 7.0f;
    const float bottomReserve = multiline ? 17.0f : 10.0f;
    const float rightReserve = multiline ? 11.0f : 0.0f;
    Rectangle viewport = {
        rect.x + sidePadding,
        rect.y + topPadding,
        rect.width - (sidePadding * 2.0f) - rightReserve,
        rect.height - topPadding - bottomReserve
    };

    viewport.width = std::max(0.0f, viewport.width);
    viewport.height = std::max(0.0f, viewport.height);
    return viewport;
}

Rectangle GUI::getHorizontalScrollbar(Rectangle rect, bool multiline) const {
    const float margin = 8.0f;
    const float thickness = 6.0f;
    const float verticalReserve = multiline ? 11.0f : 0.0f;
    return {
        rect.x + margin,
        rect.y + rect.height - margin - thickness,
        rect.width - (margin * 2.0f) - verticalReserve,
        thickness
    };
}

Rectangle GUI::getVerticalScrollbar(Rectangle rect) const {
    const float margin = 8.0f;
    const float thickness = 6.0f;
    return {
        rect.x + rect.width - margin - thickness,
        rect.y + margin,
        thickness,
        rect.height - (margin * 2.0f) - 11.0f
    };
}

float GUI::measureMaxLineWidth(const std::string& text, int fontSize) const {
    float maxWidth = 0.0f;
    for (const std::string& line : splitLines(text)) {
        maxWidth = std::max(maxWidth, (float)MeasureText(line.c_str(), fontSize));
    }
    return maxWidth;
}

float GUI::getMaxScrollX(Rectangle rect, const std::string& text, int fontSize, bool multiline) const {
    Rectangle viewport = getTextViewport(rect, multiline);
    return std::max(0.0f, measureMaxLineWidth(text, fontSize) - viewport.width);
}

float GUI::getMaxScrollY(Rectangle rect, const std::string& text, int fontSize) const {
    const float lineHeight = fontSize + 7.0f;
    Rectangle viewport = getTextViewport(rect, true);
    return std::max(0.0f, splitLines(text).size() * lineHeight - viewport.height);
}

Rectangle GUI::getHorizontalThumb(Rectangle rect, const std::string& text, int fontSize, bool multiline, float scrollX) const {
    Rectangle track = getHorizontalScrollbar(rect, multiline);
    Rectangle viewport = getTextViewport(rect, multiline);
    float contentWidth = std::max(viewport.width, measureMaxLineWidth(text, fontSize));
    float thumbWidth = (contentWidth <= 0.0f) ? track.width : track.width * (viewport.width / contentWidth);
    thumbWidth = std::clamp(thumbWidth, 18.0f, track.width);

    float maxScrollX = getMaxScrollX(rect, text, fontSize, multiline);
    float travel = std::max(0.0f, track.width - thumbWidth);
    float thumbX = track.x + ((maxScrollX > 0.0f) ? (scrollX / maxScrollX) * travel : 0.0f);
    return { thumbX, track.y, thumbWidth, track.height };
}

Rectangle GUI::getVerticalThumb(Rectangle rect, const std::string& text, int fontSize, float scrollY) const {
    Rectangle track = getVerticalScrollbar(rect);
    const float lineHeight = fontSize + 7.0f;
    Rectangle viewport = getTextViewport(rect, true);
    float contentHeight = std::max(viewport.height, splitLines(text).size() * lineHeight);
    float thumbHeight = (contentHeight <= 0.0f) ? track.height : track.height * (viewport.height / contentHeight);
    thumbHeight = std::clamp(thumbHeight, 18.0f, track.height);

    float maxScrollY = getMaxScrollY(rect, text, fontSize);
    float travel = std::max(0.0f, track.height - thumbHeight);
    float thumbY = track.y + ((maxScrollY > 0.0f) ? (scrollY / maxScrollY) * travel : 0.0f);
    return { track.x, thumbY, track.width, thumbHeight };
}

void GUI::drawScrollbars(Rectangle rect, const std::string& text, int fontSize, bool active, bool multiline, float scrollX, float scrollY) {
    const Color trackColor = { 48, 71, 90, (unsigned char)(active ? 210 : 150) };
    const Color disabledTrackColor = { 40, 58, 73, 100 };
    const Color thumbColor = active ? Color{ 178, 219, 240, 235 } : Color{ 117, 151, 173, 210 };

    Rectangle hTrack = getHorizontalScrollbar(rect, multiline);
    bool hEnabled = getMaxScrollX(rect, text, fontSize, multiline) > 0.0f;
    DrawRectangleRec(hTrack, hEnabled ? trackColor : disabledTrackColor);
    DrawRectangleRec(getHorizontalThumb(rect, text, fontSize, multiline, scrollX), hEnabled ? thumbColor : Color{ 91, 116, 132, 140 });

    if (multiline) {
        Rectangle vTrack = getVerticalScrollbar(rect);
        bool vEnabled = getMaxScrollY(rect, text, fontSize) > 0.0f;
        DrawRectangleRec(vTrack, vEnabled ? trackColor : disabledTrackColor);
        DrawRectangleRec(getVerticalThumb(rect, text, fontSize, scrollY), vEnabled ? thumbColor : Color{ 91, 116, 132, 140 });
    }
}

static size_t countLinesBeforeIndex(const std::string& text, size_t cursor) {
    size_t line = 0;
    cursor = std::min(cursor, text.size());
    for (size_t i = 0; i < cursor; i++) {
        if (text[i] == '\n') {
            line++;
        }
    }
    return line;
}

static size_t getLineStartBeforeIndex(const std::string& text, size_t cursor) {
    cursor = std::min(cursor, text.size());
    size_t lineStart = 0;
    for (size_t i = 0; i < cursor; i++) {
        if (text[i] == '\n') {
            lineStart = i + 1;
        }
    }
    return lineStart;
}

static size_t getLineEndFromStart(const std::string& text, size_t lineStart) {
    size_t lineEnd = text.find('\n', lineStart);
    return lineEnd == std::string::npos ? text.size() : lineEnd;
}

static size_t getIndexFromLineColumn(const std::string& text, size_t targetLine, size_t targetColumn) {
    size_t line = 0;
    size_t lineStart = 0;

    while (line < targetLine) {
        size_t next = text.find('\n', lineStart);
        if (next == std::string::npos) {
            lineStart = text.size();
            break;
        }
        lineStart = next + 1;
        line++;
    }

    size_t lineEnd = getLineEndFromStart(text, lineStart);
    return std::min(lineStart + targetColumn, lineEnd);
}

static size_t getColumnFromX(const std::string& line, float targetX, int fontSize) {
    if (targetX <= 0.0f) {
        return 0;
    }

    for (size_t i = 0; i < line.size(); i++) {
        std::string left = line.substr(0, i);
        std::string withChar = line.substr(0, i + 1);
        float leftWidth = (float)MeasureText(left.c_str(), fontSize);
        float charWidth = (float)MeasureText(withChar.c_str(), fontSize) - leftWidth;
        if (targetX < leftWidth + (charWidth / 2.0f)) {
            return i;
        }
    }

    return line.size();
}

size_t GUI::getCursorFromPoint(Rectangle rect, const std::string& text, int fontSize, bool multiline, float scrollX, float scrollY, Vector2 point) const {
    const float lineHeight = fontSize + 7.0f;
    Rectangle viewport = getTextViewport(rect, multiline);

    if (!multiline) {
        return getColumnFromX(text, point.x - viewport.x + scrollX, fontSize);
    }

    std::vector<std::string> lines = splitLines(text);
    size_t line = (size_t)std::max(0.0f, (point.y - viewport.y + scrollY) / lineHeight);
    line = std::min(line, lines.size() - 1);
    size_t column = getColumnFromX(lines[line], point.x - viewport.x + scrollX, fontSize);
    return getIndexFromLineColumn(text, line, column);
}

void GUI::moveCursorVertical(const std::string& text, size_t& cursor, int direction) const {
    size_t currentLine = countLinesBeforeIndex(text, cursor);
    size_t lineStart = getLineStartBeforeIndex(text, cursor);
    size_t column = cursor - lineStart;

    if (direction < 0) {
        if (currentLine == 0) {
            return;
        }
        cursor = getIndexFromLineColumn(text, currentLine - 1, column);
    } else {
        std::vector<std::string> lines = splitLines(text);
        if (currentLine + 1 >= lines.size()) {
            return;
        }
        cursor = getIndexFromLineColumn(text, currentLine + 1, column);
    }
}

void GUI::clampScroll(Rectangle rect, const std::string& text, int fontSize, bool multiline, float& scrollX, float& scrollY) const {
    float maxScrollX = getMaxScrollX(rect, text, fontSize, multiline);
    scrollX = std::clamp(scrollX, 0.0f, maxScrollX);

    if (multiline) {
        float maxScrollY = getMaxScrollY(rect, text, fontSize);
        scrollY = std::clamp(scrollY, 0.0f, maxScrollY);
    } else {
        scrollY = 0.0f;
    }
}

void GUI::keepCaretVisible(Rectangle rect, const std::string& text, size_t cursor, int fontSize, bool multiline, float& scrollX, float& scrollY) const {
    const float lineHeight = fontSize + 7.0f;
    Rectangle viewport = getTextViewport(rect, multiline);
    cursor = std::min(cursor, text.size());

    size_t lineIndex = multiline ? countLinesBeforeIndex(text, cursor) : 0;
    size_t lineStart = multiline ? getLineStartBeforeIndex(text, cursor) : 0;
    std::string currentLine = text.substr(lineStart, cursor - lineStart);

    float caretX = (float)MeasureText(currentLine.c_str(), fontSize);
    if (caretX - scrollX > viewport.width) {
        scrollX = caretX - viewport.width;
    } else if (caretX < scrollX) {
        scrollX = caretX;
    }

    if (multiline) {
        float caretY = lineIndex * lineHeight;
        if (caretY + lineHeight - scrollY > viewport.height) {
            scrollY = caretY + lineHeight - viewport.height;
        } else if (caretY < scrollY) {
            scrollY = caretY;
        }
    }

    clampScroll(rect, text, fontSize, multiline, scrollX, scrollY);
}

void GUI::drawInputBox(Rectangle rect, const std::string& text, const char* placeholder, bool active, bool multiline, float& scrollX, float& scrollY, size_t cursor) {
    const int fontSize = 24;
    const float lineHeight = fontSize + 7.0f;
    const Color boxFill = { 11, 28, 43, 220 };
    const Color innerLine = { 193, 222, 238, 210 };
    const Color outerLine = active ? SKYBLUE : Color{ 82, 118, 145, 230 };
    const Color textColor = { 225, 236, 244, 255 };
    const Color placeholderColor = { 152, 169, 183, 175 };

    clampScroll(rect, text, fontSize, multiline, scrollX, scrollY);

    DrawRectangleRec({ rect.x + 3, rect.y + 4, rect.width, rect.height }, Fade(BLACK, 0.35f));
    DrawRectangleRec(rect, boxFill);
    DrawRectangleLinesEx(rect, active ? 3.0f : 2.0f, outerLine);
    DrawRectangleLinesEx({ rect.x + 4, rect.y + 4, rect.width - 8, rect.height - 8 }, 1.0f, innerLine);

    Rectangle viewport = getTextViewport(rect, multiline);
    BeginScissorMode((int)viewport.x, (int)viewport.y, (int)viewport.width, (int)viewport.height);

    if (text.empty()) {
        float placeholderY = multiline ? viewport.y : viewport.y + ((viewport.height - fontSize) / 2.0f) - 1.0f;
        DrawText(placeholder, viewport.x, placeholderY, fontSize, placeholderColor);
    } else if (multiline) {
        std::vector<std::string> lines = splitLines(text);
        for (size_t i = 0; i < lines.size(); i++) {
            float lineY = viewport.y + (i * lineHeight) - scrollY;
            if (lineY + lineHeight < viewport.y || lineY > viewport.y + viewport.height) {
                continue;
            }
            DrawText(lines[i].c_str(), viewport.x - scrollX, lineY, fontSize, textColor);
        }
    } else {
        float textY = viewport.y + ((viewport.height - fontSize) / 2.0f) - 1.0f;
        DrawText(text.c_str(), viewport.x - scrollX, textY, fontSize, textColor);
    }

    if (active && (framesCounter / 20) % 2 == 0) {
        cursor = std::min(cursor, text.size());
        size_t lineIndex = multiline ? countLinesBeforeIndex(text, cursor) : 0;
        size_t lineStart = multiline ? getLineStartBeforeIndex(text, cursor) : 0;
        std::string beforeCursor = text.substr(lineStart, cursor - lineStart);
        float cursorX = viewport.x + MeasureText(beforeCursor.c_str(), fontSize) - scrollX + 2.0f;
        float cursorY = multiline
            ? viewport.y + (lineIndex * lineHeight) - scrollY
            : viewport.y + ((viewport.height - fontSize) / 2.0f) - 1.0f;

        DrawRectangle(cursorX, cursorY, 2, multiline ? fontSize : rect.height - 18.0f, textColor);
    }

    EndScissorMode();
    drawScrollbars(rect, text, fontSize, active, multiline, scrollX, scrollY);
}

void GUI::appendTextToActiveField(const std::string& text) {
    std::string* targetInput = inputForField(activeField);
    size_t* targetCursor = cursorForField(activeField);
    bool multiline = isMultilineField(activeField);

    if (targetInput == nullptr || targetCursor == nullptr) {
        return;
    }

    *targetCursor = std::min(*targetCursor, targetInput->size());

    bool previousWasCarriageReturn = false;
    for (char c : text) {
        unsigned char ch = static_cast<unsigned char>(c);

        if (c == '\r') {
            if (multiline) {
                targetInput->insert(*targetCursor, 1, '\n');
                (*targetCursor)++;
            }
            previousWasCarriageReturn = true;
            continue;
        }

        if (c == '\n') {
            if (multiline && !previousWasCarriageReturn) {
                targetInput->insert(*targetCursor, 1, '\n');
                (*targetCursor)++;
            }
            previousWasCarriageReturn = false;
            continue;
        }

        previousWasCarriageReturn = false;
        if (activeField <= 2) {
            if (std::isdigit(ch)) {
                targetInput->insert(*targetCursor, 1, c);
                (*targetCursor)++;
            }
        } else if (ch >= 32 && ch <= 126) {
            targetInput->insert(*targetCursor, 1, c);
            (*targetCursor)++;
        }
    }
}

void GUI::handleInputs() {
    Vector2 mouse = GetMousePosition();
    
    float scale = std::min((float)GetScreenWidth()/VIRTUAL_WIDTH, (float)GetScreenHeight()/VIRTUAL_HEIGHT);
    Vector2 virtualMouse = {
        (mouse.x - (GetScreenWidth() - (VIRTUAL_WIDTH * scale)) * 0.5f) / scale,
        (mouse.y - (GetScreenHeight() - (VIRTUAL_HEIGHT * scale)) * 0.5f) / scale
    };

    int hoveredField = 0;
    for (int field = 1; field <= 4; field++) {
        if (CheckCollisionPointRec(virtualMouse, rectForField(field))) {
            hoveredField = field;
            break;
        }
    }

    bool hoveringScrollbar = false;
    if (hoveredField > 0) {
        std::string* hoveredInput = inputForField(hoveredField);
        bool hoveredMultiline = isMultilineField(hoveredField);
        int hoveredFontSize = 24;
        Rectangle hoveredRect = rectForField(hoveredField);
        hoveringScrollbar = CheckCollisionPointRec(virtualMouse, getHorizontalScrollbar(hoveredRect, hoveredMultiline));
        if (hoveredMultiline) {
            hoveringScrollbar = hoveringScrollbar || CheckCollisionPointRec(virtualMouse, getVerticalScrollbar(hoveredRect));
        }
        hoveringScrollbar = hoveringScrollbar && hoveredInput != nullptr && (
            getMaxScrollX(hoveredRect, *hoveredInput, hoveredFontSize, hoveredMultiline) > 0.0f ||
            (hoveredMultiline && getMaxScrollY(hoveredRect, *hoveredInput, hoveredFontSize) > 0.0f)
        );
    }

    SetMouseCursor(hoveredField > 0 && !hoveringScrollbar ? MOUSE_CURSOR_IBEAM : MOUSE_CURSOR_DEFAULT);

    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        scrollbarDragField = 0;
        scrollbarDragHorizontal = false;
        scrollbarDragOffset = 0.0f;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        activeField = 0;

        if (hoveredField > 0) {
            activeField = hoveredField;
            std::string* clickedInput = inputForField(activeField);
            size_t* clickedCursor = cursorForField(activeField);
            bool multiline = isMultilineField(activeField);
            int fontSize = 24;
            Rectangle activeRect = rectForField(activeField);

            float* activeScrollX = activeField == 1 ? &rowsScrollX :
                                   activeField == 2 ? &colsScrollX :
                                   activeField == 3 ? &gridScrollX : &costScrollX;
            float* activeScrollY = activeField == 1 ? &rowsScrollY :
                                   activeField == 2 ? &colsScrollY :
                                   activeField == 3 ? &gridScrollY : &costScrollY;

            Rectangle hTrack = getHorizontalScrollbar(activeRect, multiline);
            Rectangle hThumb = getHorizontalThumb(activeRect, *clickedInput, fontSize, multiline, *activeScrollX);
            Rectangle vTrack = multiline ? getVerticalScrollbar(activeRect) : Rectangle{ 0, 0, 0, 0 };
            Rectangle vThumb = multiline ? getVerticalThumb(activeRect, *clickedInput, fontSize, *activeScrollY) : Rectangle{ 0, 0, 0, 0 };

            bool canScrollX = getMaxScrollX(activeRect, *clickedInput, fontSize, multiline) > 0.0f;
            bool canScrollY = multiline && getMaxScrollY(activeRect, *clickedInput, fontSize) > 0.0f;

            if (canScrollX && CheckCollisionPointRec(virtualMouse, hTrack)) {
                scrollbarDragField = activeField;
                scrollbarDragHorizontal = true;
                scrollbarDragOffset = CheckCollisionPointRec(virtualMouse, hThumb) ? virtualMouse.x - hThumb.x : hThumb.width / 2.0f;
            } else if (canScrollY && CheckCollisionPointRec(virtualMouse, vTrack)) {
                scrollbarDragField = activeField;
                scrollbarDragHorizontal = false;
                scrollbarDragOffset = CheckCollisionPointRec(virtualMouse, vThumb) ? virtualMouse.y - vThumb.y : vThumb.height / 2.0f;
            } else if (clickedInput != nullptr && clickedCursor != nullptr) {
                *clickedCursor = getCursorFromPoint(activeRect, *clickedInput, fontSize, multiline, *activeScrollX, *activeScrollY, virtualMouse);
                keepCaretVisible(activeRect, *clickedInput, *clickedCursor, fontSize, multiline, *activeScrollX, *activeScrollY);
            }
        }
    }

    if (scrollbarDragField > 0 && IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        std::string* dragInput = inputForField(scrollbarDragField);
        bool multiline = isMultilineField(scrollbarDragField);
        int fontSize = 24;
        Rectangle dragRect = rectForField(scrollbarDragField);
        float* dragScrollX = scrollbarDragField == 1 ? &rowsScrollX :
                             scrollbarDragField == 2 ? &colsScrollX :
                             scrollbarDragField == 3 ? &gridScrollX : &costScrollX;
        float* dragScrollY = scrollbarDragField == 1 ? &rowsScrollY :
                             scrollbarDragField == 2 ? &colsScrollY :
                             scrollbarDragField == 3 ? &gridScrollY : &costScrollY;

        if (dragInput != nullptr) {
            if (scrollbarDragHorizontal) {
                Rectangle track = getHorizontalScrollbar(dragRect, multiline);
                Rectangle thumb = getHorizontalThumb(dragRect, *dragInput, fontSize, multiline, *dragScrollX);
                float travel = std::max(1.0f, track.width - thumb.width);
                float thumbX = std::clamp(virtualMouse.x - scrollbarDragOffset, track.x, track.x + travel);
                *dragScrollX = ((thumbX - track.x) / travel) * getMaxScrollX(dragRect, *dragInput, fontSize, multiline);
            } else {
                Rectangle track = getVerticalScrollbar(dragRect);
                Rectangle thumb = getVerticalThumb(dragRect, *dragInput, fontSize, *dragScrollY);
                float travel = std::max(1.0f, track.height - thumb.height);
                float thumbY = std::clamp(virtualMouse.y - scrollbarDragOffset, track.y, track.y + travel);
                *dragScrollY = ((thumbY - track.y) / travel) * getMaxScrollY(dragRect, *dragInput, fontSize);
            }
            clampScroll(dragRect, *dragInput, fontSize, multiline, *dragScrollX, *dragScrollY);
        }
    }

    if (activeField > 0) {
        Rectangle activeRect = rectForField(activeField);
        std::string* activeInput = inputForField(activeField);
        size_t* activeCursor = cursorForField(activeField);
        bool multiline = isMultilineField(activeField);
        int fontSize = 24;
        bool textChanged = false;
        bool cursorMoved = false;

        float* activeScrollX = activeField == 1 ? &rowsScrollX :
                               activeField == 2 ? &colsScrollX :
                               activeField == 3 ? &gridScrollX : &costScrollX;
        float* activeScrollY = activeField == 1 ? &rowsScrollY :
                               activeField == 2 ? &colsScrollY :
                               activeField == 3 ? &gridScrollY : &costScrollY;

        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f && CheckCollisionPointRec(virtualMouse, activeRect)) {
            bool horizontalScroll = !multiline || IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
            if (horizontalScroll) {
                *activeScrollX -= wheel * 42.0f;
            } else {
                *activeScrollY -= wheel * 42.0f;
            }
        }

        bool ctrlDown = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
        int key = GetCharPressed();
        while (key > 0) {
            if (!ctrlDown && key >= 32 && key <= 126) {
                appendTextToActiveField(std::string(1, (char)key));
                textChanged = true;
            }
            key = GetCharPressed();
        }

        if (ctrlDown && IsKeyPressed(KEY_V)) {
            const char* clipboardText = GetClipboardText();
            if (clipboardText != nullptr) {
                appendTextToActiveField(clipboardText);
                textChanged = true;
            }
        }

        if (activeInput != nullptr && activeCursor != nullptr) {
            *activeCursor = std::min(*activeCursor, activeInput->size());

            if (IsKeyPressed(KEY_BACKSPACE) && *activeCursor > 0) {
                activeInput->erase(*activeCursor - 1, 1);
                (*activeCursor)--;
                textChanged = true;
            }

            if (IsKeyPressed(KEY_DELETE) && *activeCursor < activeInput->size()) {
                activeInput->erase(*activeCursor, 1);
                textChanged = true;
            }

            if (IsKeyPressed(KEY_ENTER) && multiline) {
                activeInput->insert(*activeCursor, 1, '\n');
                (*activeCursor)++;
                textChanged = true;
            }

            if (IsKeyPressed(KEY_LEFT) && *activeCursor > 0) {
                (*activeCursor)--;
                cursorMoved = true;
            }

            if (IsKeyPressed(KEY_RIGHT) && *activeCursor < activeInput->size()) {
                (*activeCursor)++;
                cursorMoved = true;
            }

            if (IsKeyPressed(KEY_UP) && multiline) {
                moveCursorVertical(*activeInput, *activeCursor, -1);
                cursorMoved = true;
            }

            if (IsKeyPressed(KEY_DOWN) && multiline) {
                moveCursorVertical(*activeInput, *activeCursor, 1);
                cursorMoved = true;
            }

            if (IsKeyPressed(KEY_HOME)) {
                *activeCursor = multiline ? getLineStartBeforeIndex(*activeInput, *activeCursor) : 0;
                cursorMoved = true;
            }

            if (IsKeyPressed(KEY_END)) {
                *activeCursor = multiline ? getLineEndFromStart(*activeInput, getLineStartBeforeIndex(*activeInput, *activeCursor)) : activeInput->size();
                cursorMoved = true;
            }
        }

        if (IsKeyPressed(KEY_TAB)) {
            activeField = (activeField % 4) + 1;
            activeInput = inputForField(activeField);
            activeCursor = cursorForField(activeField);
            activeRect = rectForField(activeField);
            multiline = isMultilineField(activeField);
            fontSize = 24;
            activeScrollX = activeField == 1 ? &rowsScrollX :
                            activeField == 2 ? &colsScrollX :
                            activeField == 3 ? &gridScrollX : &costScrollX;
            activeScrollY = activeField == 1 ? &rowsScrollY :
                            activeField == 2 ? &colsScrollY :
                            activeField == 3 ? &gridScrollY : &costScrollY;
            cursorMoved = true;
        }

        if ((textChanged || cursorMoved) && activeInput != nullptr && activeCursor != nullptr) {
            keepCaretVisible(activeRect, *activeInput, *activeCursor, fontSize, multiline, *activeScrollX, *activeScrollY);
        } else if (activeInput != nullptr) {
            clampScroll(activeRect, *activeInput, fontSize, multiline, *activeScrollX, *activeScrollY);
        }
    }
    
    framesCounter++;
}
