#include "../headers/GUI.hpp"
#include "../headers/BFS.hpp"
#include "../headers/BestFirstSearch.hpp"
#include "../headers/FileDialog.hpp"
#include "../headers/Heuristic.hpp"
#include "../headers/Reader.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>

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
    if (field == 5) return &playbackStepInput;
    return nullptr;
}

size_t* GUI::cursorForField(int field) {
    if (field == 1) return &rowsCursor;
    if (field == 2) return &colsCursor;
    if (field == 3) return &gridCursor;
    if (field == 4) return &costCursor;
    if (field == 5) return &playbackStepCursor;
    return nullptr;
}

Rectangle GUI::rectForField(int field) const {
    if (field == 1) return rowsRect;
    if (field == 2) return colsRect;
    if (field == 3) return gridRect;
    if (field == 4) return costRect;
    if (field == 5) return playbackStepInputRect;
    return { 0, 0, 0, 0 };
}

const std::string* GUI::outputForField(int field) const {
    if (field == 1) return &solutionText;
    if (field == 2) return &solutionCostText;
    if (field == 3) return &solutionIterationsText;
    if (field == 4) return &solutionTimeText;
    if (field == 5) return &solutionPlaybackText;
    return nullptr;
}

float* GUI::outputScrollForField(int field) {
    if (field == 1) return &solutionScrollX;
    if (field == 2) return &solutionCostScrollX;
    if (field == 3) return &solutionIterationsScrollX;
    if (field == 4) return &solutionTimeScrollX;
    if (field == 5) return &solutionPlaybackScrollX;
    return nullptr;
}

Rectangle GUI::outputRectForField(int field) const {
    if (field == 1) return solutionOutputRect;
    if (field == 2) return costOutputRect;
    if (field == 3) return iterationsOutputRect;
    if (field == 4) return timeOutputRect;
    if (field == 5) return playbackOutputRect;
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

Rectangle GUI::getOutputTextViewport(Rectangle rect) const {
    const float sidePadding = 10.0f;
    const float topPadding = 5.0f;
    const float bottomReserve = 13.0f;
    return {
        rect.x + sidePadding,
        rect.y + topPadding,
        std::max(0.0f, rect.width - (sidePadding * 2.0f)),
        std::max(0.0f, rect.height - topPadding - bottomReserve)
    };
}

Rectangle GUI::getOutputHorizontalScrollbar(Rectangle rect) const {
    const float margin = 7.0f;
    const float thickness = 4.0f;
    return {
        rect.x + margin,
        rect.y + rect.height - margin - thickness,
        rect.width - (margin * 2.0f),
        thickness
    };
}

float GUI::measureMaxLineWidth(const std::string& text, int fontSize) const {
    float maxWidth = 0.0f;
    for (const std::string& line : splitLines(text)) {
        maxWidth = std::max(maxWidth, (float)MeasureText(line.c_str(), fontSize));
    }
    return maxWidth;
}

float GUI::getOutputMaxScrollX(Rectangle rect, const std::string& text, int fontSize) const {
    Rectangle viewport = getOutputTextViewport(rect);
    return std::max(0.0f, measureMaxLineWidth(text, fontSize) - viewport.width);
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

bool GUI::isBoardLoaded(const Board& board) const {
    return board.rows > 0 && board.cols > 0 && !board.grid.empty() && !board.costs.empty();
}

bool GUI::heuristicButtonsEnabled(const Board& board) const {
    return isBoardLoaded(board) &&
           selectedAlgorithm != SelectedAlgorithm::UCS &&
           selectedAlgorithm != SelectedAlgorithm::BFS;
}

bool GUI::processButtonEnabled(const Board& board) const {
    if (!isBoardLoaded(board) || selectedAlgorithm == SelectedAlgorithm::None) {
        return false;
    }

    if (selectedAlgorithm == SelectedAlgorithm::UCS || selectedAlgorithm == SelectedAlgorithm::BFS) {
        return true;
    }

    return selectedHeuristic != SelectedHeuristic::None;
}

bool GUI::parsePlaybackStep(int& step) const {
    if (!playbackAvailable || playbackStepInput.empty()) {
        return false;
    }

    for (char c : playbackStepInput) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    try {
        size_t parsedLength = 0;
        int parsedStep = std::stoi(playbackStepInput, &parsedLength);
        if (parsedLength != playbackStepInput.size()) {
            return false;
        }

        step = parsedStep;
        return step >= 0 && step <= totalPlaybackSteps;
    } catch (const std::exception&) {
        return false;
    }
}

bool GUI::playbackCheckButtonEnabled() const {
    int step = 0;
    return !playbackAnimating && parsePlaybackStep(step);
}

bool GUI::playbackPlayButtonEnabled() const {
    if (playbackAnimating) {
        return true;
    }

    int step = 0;
    if (!playbackAvailable || !parsePlaybackStep(step)) {
        return false;
    }

    return playbackReverse ? step > 0 : step < totalPlaybackSteps;
}

bool GUI::playbackBackwardButtonEnabled() const {
    return playbackAvailable && !playbackAnimating && currentPlaybackStep > 0;
}

bool GUI::playbackForwardButtonEnabled() const {
    return playbackAvailable && !playbackAnimating && currentPlaybackStep < totalPlaybackSteps;
}

bool GUI::saveSolutionButtonEnabled() const {
    return !solutionText.empty();
}

bool GUI::getPlaybackPosition(int step, int& x, int& y, int* nextNumber) const {
    if (!playbackAvailable || step < 0 || step > totalPlaybackSteps) {
        return false;
    }

    x = playbackBaseBoard.start_x;
    y = playbackBaseBoard.start_y;
    int requiredNumber = (playbackBaseBoard.max_target_number == -1) ? 1 : 0;
    int stepLimit = std::clamp(step, 0, (int)solutionPath.size());

    for (int i = 0; i < stepLimit; i++) {
        int dx = 0;
        int dy = 0;
        char dir = solutionPath[i];
        if (dir == 'U') dy = -1;
        else if (dir == 'D') dy = 1;
        else if (dir == 'L') dx = -1;
        else if (dir == 'R') dx = 1;
        else return false;

        bool moved = false;
        while (true) {
            int nx = x + dx;
            int ny = y + dy;

            if (nx < 0 || nx >= playbackBaseBoard.cols || ny < 0 || ny >= playbackBaseBoard.rows) {
                return false;
            }

            char cell = playbackBaseBoard.grid[ny][nx];
            if (cell == 'X') {
                break;
            }
            if (cell == 'L') {
                return false;
            }

            x = nx;
            y = ny;
            moved = true;

            if (cell >= '0' && cell <= '9') {
                int num = cell - '0';
                if (num == requiredNumber) {
                    requiredNumber++;
                } else if (num > requiredNumber) {
                    return false;
                }
            }
        }

        if (!moved) {
            return false;
        }
    }

    if (nextNumber != nullptr) {
        *nextNumber = requiredNumber;
    }

    return true;
}

bool GUI::buildPlaybackBoard(int step, Board& displayBoard) const {
    int x = 0;
    int y = 0;
    if (!getPlaybackPosition(step, x, y)) {
        return false;
    }

    displayBoard = playbackBaseBoard;

    if (step > 0) {
        displayBoard.grid[playbackBaseBoard.start_y][playbackBaseBoard.start_x] = '*';
    }
    displayBoard.grid[y][x] = 'Z';
    displayBoard.start_x = x;
    displayBoard.start_y = y;
    return true;
}

float GUI::playbackSpeedMultiplier() const {
    const float speeds[] = { 0.25f, 0.5f, 1.0f, 1.25f, 1.5f, 2.0f };
    return speeds[std::clamp(playbackSpeedIndex, 0, 5)];
}

float GUI::speedSliderXForIndex(int index) const {
    index = std::clamp(index, 0, 5);
    return playbackSpeedTrackRect.x + ((float)index / 5.0f) * playbackSpeedTrackRect.width;
}

int GUI::speedIndexFromPoint(float x) const {
    float ratio = (x - playbackSpeedTrackRect.x) / playbackSpeedTrackRect.width;
    int index = (int)(ratio * 5.0f + 0.5f);
    return std::clamp(index, 0, 5);
}

void GUI::setPlaybackStepInput(int step) {
    step = std::clamp(step, 0, std::max(0, totalPlaybackSteps));
    playbackStepInput = std::to_string(step);
    playbackStepCursor = playbackStepInput.size();
    playbackStepScrollX = 0.0f;
    playbackStepScrollY = 0.0f;
}

void GUI::setPlaybackStep(Board& board, int step) {
    Board displayBoard{};
    if (!buildPlaybackBoard(step, displayBoard)) {
        return;
    }

    currentPlaybackStep = step;
    setPlaybackStepInput(step);
    board = displayBoard;
}

void GUI::stepPlayback(Board& board, int delta) {
    int nextStep = currentPlaybackStep + delta;
    nextStep = std::clamp(nextStep, 0, std::max(0, totalPlaybackSteps));
    setPlaybackStep(board, nextStep);
}

void GUI::applyPlaybackStep(Board& board) {
    int step = 0;
    if (!parsePlaybackStep(step)) {
        return;
    }

    setPlaybackStep(board, step);
}

void GUI::updatePlaybackAnimation(Board& board) {
    if (!playbackAnimating || !playbackAvailable) {
        return;
    }

    int direction = playbackReverse ? -1 : 1;
    if ((direction < 0 && currentPlaybackStep <= 0) ||
        (direction > 0 && currentPlaybackStep >= totalPlaybackSteps)) {
        playbackAnimating = false;
        playbackTimer = 0.0f;
        return;
    }

    playbackTimer += GetFrameTime() * playbackSpeedMultiplier();
    while (playbackTimer >= 1.0f && playbackAnimating) {
        playbackTimer -= 1.0f;
        stepPlayback(board, direction);

        if ((direction < 0 && currentPlaybackStep <= 0) ||
            (direction > 0 && currentPlaybackStep >= totalPlaybackSteps)) {
            playbackAnimating = false;
            playbackTimer = 0.0f;
        }
    }
}

void GUI::clearSolutionResult() {
    solutionText.clear();
    solutionCostText.clear();
    solutionIterationsText.clear();
    solutionTimeText.clear();
    solutionPlaybackText.clear();
    solutionPath.clear();
    playbackStepInput.clear();
    playbackStepCursor = 0;
    playbackStepScrollX = 0.0f;
    playbackStepScrollY = 0.0f;
    playbackAvailable = false;
    totalPlaybackSteps = -1;
    currentPlaybackStep = 0;
    playbackAnimating = false;
    playbackTimer = 0.0f;
    solutionScrollX = 0.0f;
    solutionCostScrollX = 0.0f;
    solutionIterationsScrollX = 0.0f;
    solutionTimeScrollX = 0.0f;
    solutionPlaybackScrollX = 0.0f;
}

bool GUI::isAlgorithmSelected(SelectedAlgorithm algorithm) const {
    return selectedAlgorithm == algorithm;
}

bool GUI::isHeuristicSelected(SelectedHeuristic heuristic) const {
    return selectedHeuristic == heuristic;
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

Rectangle GUI::getOutputHorizontalThumb(Rectangle rect, const std::string& text, int fontSize, float scrollX) const {
    Rectangle track = getOutputHorizontalScrollbar(rect);
    Rectangle viewport = getOutputTextViewport(rect);
    float contentWidth = std::max(viewport.width, measureMaxLineWidth(text, fontSize));
    float thumbWidth = (contentWidth <= 0.0f) ? track.width : track.width * (viewport.width / contentWidth);
    thumbWidth = std::clamp(thumbWidth, 18.0f, track.width);

    float maxScrollX = getOutputMaxScrollX(rect, text, fontSize);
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

void GUI::drawOutputBox(Rectangle rect, const std::string& text, float& scrollX) {
    const Color boxFill = { 11, 28, 43, 220 };
    const Color innerLine = { 193, 222, 238, 190 };
    const Color outerLine = { 82, 118, 145, 230 };
    const Color textColor = { 225, 236, 244, 255 };
    const Color trackColor = { 48, 71, 90, 150 };
    const Color disabledTrackColor = { 40, 58, 73, 100 };
    const Color thumbColor = { 117, 151, 173, 210 };

    scrollX = std::clamp(scrollX, 0.0f, getOutputMaxScrollX(rect, text, RESULT_FONT_SIZE));

    DrawRectangleRec({ rect.x + 3, rect.y + 4, rect.width, rect.height }, Fade(BLACK, 0.35f));
    DrawRectangleRec(rect, boxFill);
    DrawRectangleLinesEx(rect, 2.0f, outerLine);
    DrawRectangleLinesEx({ rect.x + 4, rect.y + 4, rect.width - 8, rect.height - 8 }, 1.0f, innerLine);

    Rectangle viewport = getOutputTextViewport(rect);

    BeginScissorMode((int)viewport.x, (int)viewport.y, (int)viewport.width, (int)viewport.height);
    if (!text.empty()) {
        DrawText(text.c_str(), viewport.x - scrollX, viewport.y, RESULT_FONT_SIZE, textColor);
    }
    EndScissorMode();

    Rectangle hTrack = getOutputHorizontalScrollbar(rect);
    bool hEnabled = getOutputMaxScrollX(rect, text, RESULT_FONT_SIZE) > 0.0f;
    DrawRectangleRec(hTrack, hEnabled ? trackColor : disabledTrackColor);
    DrawRectangleRec(getOutputHorizontalThumb(rect, text, RESULT_FONT_SIZE, scrollX), hEnabled ? thumbColor : Color{ 91, 116, 132, 140 });
}

void GUI::drawButton(Texture2D texture, Rectangle rect, bool hovered) {
    Color tint = hovered ? Color{ 235, 248, 255, 255 } : WHITE;
    DrawTexturePro(
        texture,
        { 0, 0, (float)texture.width, (float)texture.height },
        rect,
        { 0, 0 },
        0.0f,
        tint
    );
}

void GUI::drawSelectableButton(Texture2D texture, Rectangle rect, bool hovered, bool enabled, bool selected) {
    Color tint = WHITE;
    if (!enabled) {
        tint = Color{ 170, 194, 205, 255 };
    } else if (selected) {
        tint = Color{ 255, 218, 120, 255 };
    } else if (hovered) {
        tint = Color{ 235, 248, 255, 255 };
    }

    DrawTexturePro(
        texture,
        { 0, 0, (float)texture.width, (float)texture.height },
        rect,
        { 0, 0 },
        0.0f,
        tint
    );

    if (!enabled) {
        DrawTexturePro(
            texture,
            { 0, 0, (float)texture.width, (float)texture.height },
            rect,
            { 0, 0 },
            0.0f,
            Color{ 218, 240, 248, 58 }
        );
    }

    if (selected) {
        DrawRectangleLinesEx({ rect.x + 4, rect.y + 4, rect.width - 8, rect.height - 8 }, 3.0f, Color{ 255, 177, 45, 255 });
    }
}

void GUI::drawPlaybackControls(Vector2 virtualMouse) {
    bool backwardEnabled = playbackBackwardButtonEnabled();
    bool playEnabled = playbackPlayButtonEnabled();
    bool forwardEnabled = playbackForwardButtonEnabled();

    drawSelectableButton(
        backwardButtonTexture,
        playbackBackwardButtonRect,
        CheckCollisionPointRec(virtualMouse, playbackBackwardButtonRect),
        backwardEnabled,
        false
    );
    drawSelectableButton(
        playbackAnimating ? stopButtonTexture : playButtonTexture,
        playbackPlayStopButtonRect,
        CheckCollisionPointRec(virtualMouse, playbackPlayStopButtonRect),
        playEnabled,
        false
    );
    drawSelectableButton(
        forwardButtonTexture,
        playbackForwardButtonRect,
        CheckCollisionPointRec(virtualMouse, playbackForwardButtonRect),
        forwardEnabled,
        false
    );

    const Color activeColor = { 210, 235, 246, 235 };
    const Color disabledColor = { 117, 151, 173, 125 };
    const Color trackColor = playbackAvailable ? Color{ 82, 118, 145, 230 } : Color{ 60, 84, 101, 145 };
    const Color fillColor = playbackAvailable ? Color{ 154, 211, 238, 230 } : Color{ 91, 116, 132, 140 };
    const Color textColor = playbackAvailable ? activeColor : disabledColor;

    DrawText("Speed", 1510, 887, 20, textColor);
    DrawRectangleRec(playbackSpeedTrackRect, trackColor);
    DrawRectangleRec({
        playbackSpeedTrackRect.x,
        playbackSpeedTrackRect.y,
        speedSliderXForIndex(playbackSpeedIndex) - playbackSpeedTrackRect.x,
        playbackSpeedTrackRect.height
    }, fillColor);

    for (int i = 0; i < 6; i++) {
        float tickX = speedSliderXForIndex(i);
        DrawRectangle((int)(tickX - 2.0f), (int)(playbackSpeedTrackRect.y - 5.0f), 4, 18, trackColor);
    }

    float knobX = speedSliderXForIndex(playbackSpeedIndex);
    DrawCircle((int)knobX, (int)(playbackSpeedTrackRect.y + playbackSpeedTrackRect.height / 2.0f), 11.0f, playbackAvailable ? SKYBLUE : disabledColor);
    DrawCircleLines((int)knobX, (int)(playbackSpeedTrackRect.y + playbackSpeedTrackRect.height / 2.0f), 11.0f, activeColor);

    const char* speedLabels[] = { "0.25x", "0.5x", "1x", "1.25x", "1.5x", "2x" };
    const char* speedLabel = speedLabels[std::clamp(playbackSpeedIndex, 0, 5)];
    DrawText(speedLabel, 1650, 860, 20, textColor);

    DrawRectangleRec(playbackReverseCheckboxRect, playbackAvailable ? Color{ 11, 28, 43, 220 } : Color{ 11, 28, 43, 115 });
    DrawRectangleLinesEx(playbackReverseCheckboxRect, 2.0f, playbackAvailable ? Color{ 193, 222, 238, 210 } : disabledColor);
    if (playbackReverse) {
        DrawLineEx(
            { playbackReverseCheckboxRect.x + 6.0f, playbackReverseCheckboxRect.y + 15.0f },
            { playbackReverseCheckboxRect.x + 12.0f, playbackReverseCheckboxRect.y + 22.0f },
            3.0f,
            playbackAvailable ? Color{ 180, 230, 105, 255 } : disabledColor
        );
        DrawLineEx(
            { playbackReverseCheckboxRect.x + 12.0f, playbackReverseCheckboxRect.y + 22.0f },
            { playbackReverseCheckboxRect.x + 23.0f, playbackReverseCheckboxRect.y + 7.0f },
            3.0f,
            playbackAvailable ? Color{ 180, 230, 105, 255 } : disabledColor
        );
    }
    DrawText("Rev", 1858, 887, 18, textColor);
}

void GUI::drawErrorMessage() {
    if (errorMessage.empty()) {
        return;
    }

    std::vector<std::string> lines = splitLines(errorMessage);
    float y = loadButtonRect.y + loadButtonRect.height + 8.0f;
    const int fontSize = 17;
    const Color errorColor = { 255, 96, 82, 255 };

    for (size_t i = 0; i < lines.size() && i < 3; i++) {
        DrawText(lines[i].c_str(), loadButtonRect.x, y + (i * (fontSize + 3)), fontSize, errorColor);
    }
}

void GUI::drawSolutionResult() {
    drawOutputBox(solutionOutputRect, solutionText, solutionScrollX);
    drawOutputBox(costOutputRect, solutionCostText, solutionCostScrollX);
    drawOutputBox(iterationsOutputRect, solutionIterationsText, solutionIterationsScrollX);
    drawOutputBox(timeOutputRect, solutionTimeText, solutionTimeScrollX);
    drawOutputBox(playbackOutputRect, solutionPlaybackText, solutionPlaybackScrollX);
}

void GUI::setManualInput(int rows, int cols, const std::string& gridText, const std::string& costText) {
    rowsInput = std::to_string(rows);
    colsInput = std::to_string(cols);
    gridInput = gridText;
    costInput = costText;

    rowsCursor = rowsInput.size();
    colsCursor = colsInput.size();
    gridCursor = gridInput.size();
    costCursor = costInput.size();
    playbackStepInput.clear();
    playbackStepCursor = 0;

    rowsScrollX = rowsScrollY = 0.0f;
    colsScrollX = colsScrollY = 0.0f;
    gridScrollX = gridScrollY = 0.0f;
    costScrollX = costScrollY = 0.0f;
    playbackStepScrollX = playbackStepScrollY = 0.0f;
}

bool GUI::tryParseManualInput(Board& board) {
    try {
        std::string inputText = rowsInput + " " + colsInput + "\n" + gridInput + "\n" + costInput;
        Board parsedBoard = Reader::loadBoardFromText(inputText);
        board = parsedBoard;
        loadedBoard = parsedBoard;
        loadedBoardReady = true;
        errorMessage.clear();
        clearSolutionResult();
        return true;
    } catch (const std::exception& e) {
        board = Board{};
        loadedBoard = Board{};
        loadedBoardReady = false;
        errorMessage = e.what();
        selectedAlgorithm = SelectedAlgorithm::None;
        selectedHeuristic = SelectedHeuristic::None;
        clearSolutionResult();
        return false;
    }
}

std::string GUI::buildSolutionSaveText() const {
    std::ostringstream output;
    std::string algorithmName = "-";
    std::string heuristicName = "-";

    if (selectedAlgorithm == SelectedAlgorithm::AStar) {
        algorithmName = "A*";
    } else if (selectedAlgorithm == SelectedAlgorithm::UCS) {
        algorithmName = "UCS";
    } else if (selectedAlgorithm == SelectedAlgorithm::GBFS) {
        algorithmName = "GBFS";
    } else if (selectedAlgorithm == SelectedAlgorithm::BFS) {
        algorithmName = "BFS";
    }

    if (selectedHeuristic == SelectedHeuristic::Manhattan) {
        heuristicName = "Manhattan";
    } else if (selectedHeuristic == SelectedHeuristic::Euclidean) {
        heuristicName = "Euclidean";
    } else if (selectedHeuristic == SelectedHeuristic::Chebyshev) {
        heuristicName = "Chebyshev";
    }

    output << "Algoritma : " << algorithmName << "\n";
    output << "Heuristik : " << heuristicName << "\n";
    output << "Solusi Yang Ditemukan : " << solutionText << "\n";
    output << "Cost dari Solusi : " << solutionCostText << "\n";
    output << "Jumlah Iterasi : " << solutionIterationsText << "\n";
    output << "Waktu Eksekusi (ms) : " << solutionTimeText << "\n";
    output << "Total Langkah : " << solutionPlaybackText << "\n";

    if (!playbackAvailable) {
        return output.str();
    }

    auto writeBoard = [&output](const Board& stepBoard) {
        for (const std::string& row : stepBoard.grid) {
            output << row << "\n";
        }
    };

    Board stepBoard{};
    if (buildPlaybackBoard(0, stepBoard)) {
        output << "\nInitial\n";
        writeBoard(stepBoard);
    }

    for (int step = 1; step <= totalPlaybackSteps; step++) {
        if (!buildPlaybackBoard(step, stepBoard)) {
            break;
        }

        output << "\nStep " << step << " : " << solutionPath[step - 1] << "\n";
        writeBoard(stepBoard);
    }

    return output.str();
}

void GUI::handleSaveSolution() {
    if (!saveSolutionButtonEnabled()) {
        return;
    }

    std::string filePath = saveTextFileDialogNative("solusi");
    if (filePath.empty()) {
        return;
    }

    std::ofstream file(filePath);
    if (!file.is_open()) {
        errorMessage = "Tidak dapat menyimpan file:\n" + filePath;
        return;
    }

    file << buildSolutionSaveText();
    if (!file.good()) {
        errorMessage = "Gagal menulis solusi ke file:\n" + filePath;
        return;
    }

    errorMessage.clear();
}

void GUI::handleUploadTextFile() {
    std::string filePath = openTextFileDialogNative();
    if (filePath.empty()) {
        return;
    }

    try {
        std::string lowerPath = filePath;
        std::transform(lowerPath.begin(), lowerPath.end(), lowerPath.begin(), [](unsigned char c) {
            return (char)std::tolower(c);
        });

        if (lowerPath.size() < 4 || lowerPath.substr(lowerPath.size() - 4) != ".txt") {
            throw std::runtime_error("File input tidak valid\nHanya file .txt yang dapat diunggah");
        }

        std::ifstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("Tidak dapat membuka file: " + filePath);
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string fileText = buffer.str();
        Board parsedBoard = Reader::loadBoardFromText(fileText);

        std::vector<std::string> lines = splitLines(fileText);
        std::string uploadedGrid;
        std::string uploadedCost;
        for (int i = 0; i < parsedBoard.rows; i++) {
            if (!uploadedGrid.empty()) uploadedGrid += "\n";
            uploadedGrid += lines[i + 1];
        }
        for (int i = 0; i < parsedBoard.rows; i++) {
            if (!uploadedCost.empty()) uploadedCost += "\n";
            uploadedCost += lines[i + 1 + parsedBoard.rows];
        }

        setManualInput(parsedBoard.rows, parsedBoard.cols, uploadedGrid, uploadedCost);
        activeField = 0;
        errorMessage.clear();
        clearSolutionResult();
    } catch (const std::exception& e) {
        errorMessage = e.what();
        clearSolutionResult();
    }
}

void GUI::runSelectedAlgorithm(Board& board) {
    if (loadedBoardReady) {
        board = loadedBoard;
    }

    if (!processButtonEnabled(board)) {
        return;
    }

    PathResult result{ false, "", 0, 0, 0.0 };

    Manhattan manhattan;
    Euclidean euclidean;
    Chebyshev chebyshev;
    const Heuristic* heuristic = nullptr;

    if (selectedHeuristic == SelectedHeuristic::Manhattan) {
        heuristic = &manhattan;
    } else if (selectedHeuristic == SelectedHeuristic::Euclidean) {
        heuristic = &euclidean;
    } else if (selectedHeuristic == SelectedHeuristic::Chebyshev) {
        heuristic = &chebyshev;
    }

    if (selectedAlgorithm == SelectedAlgorithm::AStar) {
        AStar solver(heuristic);
        result = solver.solve(board);
    } else if (selectedAlgorithm == SelectedAlgorithm::GBFS) {
        GBFS solver(heuristic);
        result = solver.solve(board);
    } else if (selectedAlgorithm == SelectedAlgorithm::UCS) {
        UCS solver;
        result = solver.solve(board);
    } else if (selectedAlgorithm == SelectedAlgorithm::BFS) {
        BFS solver;
        result = solver.solve(board);
    } else {
        return;
    }

    std::ostringstream timeStream;
    timeStream << std::fixed << std::setprecision(3) << result.time_ms;

    solutionPath = result.success ? result.path : "";
    solutionText = result.success ? (result.path.empty() ? "Sudah di tujuan" : result.path) : "Tidak ditemukan";
    solutionCostText = result.success ? std::to_string(result.total_cost) : "-";
    solutionIterationsText = std::to_string(result.iterations);
    solutionTimeText = timeStream.str();
    solutionPlaybackText = result.success ? std::to_string(result.path.size()) : "-";
    playbackBaseBoard = board;
    playbackAvailable = result.success;
    totalPlaybackSteps = result.success ? (int)result.path.size() : -1;
    currentPlaybackStep = 0;
    playbackAnimating = false;
    playbackTimer = 0.0f;
    playbackStepInput = result.success ? "0" : "";
    playbackStepCursor = playbackStepInput.size();
    playbackStepScrollX = 0.0f;
    playbackStepScrollY = 0.0f;
    solutionScrollX = 0.0f;
    solutionCostScrollX = 0.0f;
    solutionIterationsScrollX = 0.0f;
    solutionTimeScrollX = 0.0f;
    solutionPlaybackScrollX = 0.0f;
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
        if (activeField <= 2 || activeField == 5) {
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

void GUI::handleInputs(Board& board) {
    Vector2 mouse = GetMousePosition();
    
    float scale = std::min((float)GetScreenWidth()/VIRTUAL_WIDTH, (float)GetScreenHeight()/VIRTUAL_HEIGHT);
    Vector2 virtualMouse = {
        (mouse.x - (GetScreenWidth() - (VIRTUAL_WIDTH * scale)) * 0.5f) / scale,
        (mouse.y - (GetScreenHeight() - (VIRTUAL_HEIGHT * scale)) * 0.5f) / scale
    };

    int hoveredField = 0;
    for (int field = 1; field <= 5; field++) {
        if (field == 5 && !playbackAvailable) {
            continue;
        }
        if (CheckCollisionPointRec(virtualMouse, rectForField(field))) {
            hoveredField = field;
            break;
        }
    }
    int hoveredOutputField = 0;
    for (int field = 1; field <= 5; field++) {
        if (CheckCollisionPointRec(virtualMouse, outputRectForField(field))) {
            hoveredOutputField = field;
            break;
        }
    }
    bool hoveredUploadButton = CheckCollisionPointRec(virtualMouse, uploadButtonRect);
    bool hoveredLoadButton = CheckCollisionPointRec(virtualMouse, loadButtonRect);
    bool hoveredAStarButton = CheckCollisionPointRec(virtualMouse, astarButtonRect);
    bool hoveredUCSButton = CheckCollisionPointRec(virtualMouse, ucsButtonRect);
    bool hoveredGBFSButton = CheckCollisionPointRec(virtualMouse, gbfsButtonRect);
    bool hoveredBFSButton = CheckCollisionPointRec(virtualMouse, bfsButtonRect);
    bool hoveredManhattanButton = CheckCollisionPointRec(virtualMouse, manhattanButtonRect);
    bool hoveredEuclideanButton = CheckCollisionPointRec(virtualMouse, euclideanButtonRect);
    bool hoveredChebyshevButton = CheckCollisionPointRec(virtualMouse, chebyshevButtonRect);
    bool hoveredProcessButton = CheckCollisionPointRec(virtualMouse, processButtonRect);
    bool hoveredSaveButton = CheckCollisionPointRec(virtualMouse, saveButtonRect);
    bool hoveredPlaybackCheckButton = CheckCollisionPointRec(virtualMouse, playbackCheckButtonRect);
    bool hoveredPlaybackBackwardButton = CheckCollisionPointRec(virtualMouse, playbackBackwardButtonRect);
    bool hoveredPlaybackPlayStopButton = CheckCollisionPointRec(virtualMouse, playbackPlayStopButtonRect);
    bool hoveredPlaybackForwardButton = CheckCollisionPointRec(virtualMouse, playbackForwardButtonRect);
    bool hoveredPlaybackReverseCheckbox = CheckCollisionPointRec(virtualMouse, playbackReverseCheckboxRect);
    Rectangle speedHitRect = {
        playbackSpeedTrackRect.x - 12.0f,
        playbackSpeedTrackRect.y - 14.0f,
        playbackSpeedTrackRect.width + 24.0f,
        36.0f
    };
    bool hoveredPlaybackSpeed = CheckCollisionPointRec(virtualMouse, speedHitRect);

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
        outputScrollbarDragField = 0;
        outputScrollbarDragOffset = 0.0f;
        speedSliderDragging = false;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        activeField = 0;

        if (hoveredUploadButton) {
            handleUploadTextFile();
        } else if (hoveredLoadButton) {
            tryParseManualInput(board);
        } else if (isBoardLoaded(board) && hoveredAStarButton) {
            selectedAlgorithm = SelectedAlgorithm::AStar;
            clearSolutionResult();
        } else if (isBoardLoaded(board) && hoveredUCSButton) {
            selectedAlgorithm = SelectedAlgorithm::UCS;
            selectedHeuristic = SelectedHeuristic::None;
            clearSolutionResult();
        } else if (isBoardLoaded(board) && hoveredGBFSButton) {
            selectedAlgorithm = SelectedAlgorithm::GBFS;
            clearSolutionResult();
        } else if (isBoardLoaded(board) && hoveredBFSButton) {
            selectedAlgorithm = SelectedAlgorithm::BFS;
            selectedHeuristic = SelectedHeuristic::None;
            clearSolutionResult();
        } else if (heuristicButtonsEnabled(board) && hoveredManhattanButton) {
            selectedHeuristic = SelectedHeuristic::Manhattan;
            clearSolutionResult();
        } else if (heuristicButtonsEnabled(board) && hoveredEuclideanButton) {
            selectedHeuristic = SelectedHeuristic::Euclidean;
            clearSolutionResult();
        } else if (heuristicButtonsEnabled(board) && hoveredChebyshevButton) {
            selectedHeuristic = SelectedHeuristic::Chebyshev;
            clearSolutionResult();
        } else if (processButtonEnabled(board) && hoveredProcessButton) {
            runSelectedAlgorithm(board);
        } else if (saveSolutionButtonEnabled() && hoveredSaveButton) {
            handleSaveSolution();
        } else if (playbackCheckButtonEnabled() && hoveredPlaybackCheckButton) {
            applyPlaybackStep(board);
        } else if (playbackBackwardButtonEnabled() && hoveredPlaybackBackwardButton) {
            int step = 0;
            if (parsePlaybackStep(step)) {
                setPlaybackStep(board, step);
            }
            stepPlayback(board, -1);
        } else if (playbackPlayButtonEnabled() && hoveredPlaybackPlayStopButton) {
            if (playbackAnimating) {
                playbackAnimating = false;
                playbackTimer = 0.0f;
            } else {
                applyPlaybackStep(board);
                playbackAnimating = true;
                playbackTimer = 0.0f;
            }
        } else if (playbackForwardButtonEnabled() && hoveredPlaybackForwardButton) {
            int step = 0;
            if (parsePlaybackStep(step)) {
                setPlaybackStep(board, step);
            }
            stepPlayback(board, 1);
        } else if (playbackAvailable && hoveredPlaybackReverseCheckbox) {
            playbackReverse = !playbackReverse;
        } else if (playbackAvailable && hoveredPlaybackSpeed) {
            playbackSpeedIndex = speedIndexFromPoint(virtualMouse.x);
            speedSliderDragging = true;
        } else if (hoveredOutputField > 0) {
            const std::string* outputText = outputForField(hoveredOutputField);
            float* outputScrollX = outputScrollForField(hoveredOutputField);
            Rectangle outputRect = outputRectForField(hoveredOutputField);

            if (outputText != nullptr && outputScrollX != nullptr) {
                Rectangle hTrack = getOutputHorizontalScrollbar(outputRect);
                Rectangle hThumb = getOutputHorizontalThumb(outputRect, *outputText, RESULT_FONT_SIZE, *outputScrollX);
                bool canScrollX = getOutputMaxScrollX(outputRect, *outputText, RESULT_FONT_SIZE) > 0.0f;

                if (canScrollX && CheckCollisionPointRec(virtualMouse, hTrack)) {
                    outputScrollbarDragField = hoveredOutputField;
                    outputScrollbarDragOffset = CheckCollisionPointRec(virtualMouse, hThumb) ? virtualMouse.x - hThumb.x : hThumb.width / 2.0f;
                }
            }
        } else if (hoveredField > 0) {
            activeField = hoveredField;
            std::string* clickedInput = inputForField(activeField);
            size_t* clickedCursor = cursorForField(activeField);
            bool multiline = isMultilineField(activeField);
            int fontSize = 24;
            Rectangle activeRect = rectForField(activeField);

            float* activeScrollX = activeField == 1 ? &rowsScrollX :
                                   activeField == 2 ? &colsScrollX :
                                   activeField == 3 ? &gridScrollX :
                                   activeField == 4 ? &costScrollX : &playbackStepScrollX;
            float* activeScrollY = activeField == 1 ? &rowsScrollY :
                                   activeField == 2 ? &colsScrollY :
                                   activeField == 3 ? &gridScrollY :
                                   activeField == 4 ? &costScrollY : &playbackStepScrollY;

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

    if (speedSliderDragging && IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        playbackSpeedIndex = speedIndexFromPoint(virtualMouse.x);
    }

    if (outputScrollbarDragField > 0 && IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        const std::string* outputText = outputForField(outputScrollbarDragField);
        float* outputScrollX = outputScrollForField(outputScrollbarDragField);
        Rectangle outputRect = outputRectForField(outputScrollbarDragField);

        if (outputText != nullptr && outputScrollX != nullptr) {
            Rectangle track = getOutputHorizontalScrollbar(outputRect);
            Rectangle thumb = getOutputHorizontalThumb(outputRect, *outputText, RESULT_FONT_SIZE, *outputScrollX);
            float travel = std::max(1.0f, track.width - thumb.width);
            float thumbX = std::clamp(virtualMouse.x - outputScrollbarDragOffset, track.x, track.x + travel);
            *outputScrollX = ((thumbX - track.x) / travel) * getOutputMaxScrollX(outputRect, *outputText, RESULT_FONT_SIZE);
            *outputScrollX = std::clamp(*outputScrollX, 0.0f, getOutputMaxScrollX(outputRect, *outputText, RESULT_FONT_SIZE));
        }
    }

    if (scrollbarDragField > 0 && IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        std::string* dragInput = inputForField(scrollbarDragField);
        bool multiline = isMultilineField(scrollbarDragField);
        int fontSize = 24;
        Rectangle dragRect = rectForField(scrollbarDragField);
        float* dragScrollX = scrollbarDragField == 1 ? &rowsScrollX :
                             scrollbarDragField == 2 ? &colsScrollX :
                             scrollbarDragField == 3 ? &gridScrollX :
                             scrollbarDragField == 4 ? &costScrollX : &playbackStepScrollX;
        float* dragScrollY = scrollbarDragField == 1 ? &rowsScrollY :
                             scrollbarDragField == 2 ? &colsScrollY :
                             scrollbarDragField == 3 ? &gridScrollY :
                             scrollbarDragField == 4 ? &costScrollY : &playbackStepScrollY;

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

    float outputWheel = GetMouseWheelMove();
    if (outputWheel != 0.0f && hoveredOutputField > 0) {
        const std::string* outputText = outputForField(hoveredOutputField);
        float* outputScrollX = outputScrollForField(hoveredOutputField);
        Rectangle outputRect = outputRectForField(hoveredOutputField);

        if (outputText != nullptr && outputScrollX != nullptr) {
            *outputScrollX -= outputWheel * 42.0f;
            *outputScrollX = std::clamp(*outputScrollX, 0.0f, getOutputMaxScrollX(outputRect, *outputText, RESULT_FONT_SIZE));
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
                               activeField == 3 ? &gridScrollX :
                               activeField == 4 ? &costScrollX : &playbackStepScrollX;
        float* activeScrollY = activeField == 1 ? &rowsScrollY :
                               activeField == 2 ? &colsScrollY :
                               activeField == 3 ? &gridScrollY :
                               activeField == 4 ? &costScrollY : &playbackStepScrollY;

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

            if (IsKeyPressed(KEY_ENTER) && activeField == 5 && playbackCheckButtonEnabled()) {
                applyPlaybackStep(board);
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
            activeField = (activeField % (playbackAvailable ? 5 : 4)) + 1;
            activeInput = inputForField(activeField);
            activeCursor = cursorForField(activeField);
            activeRect = rectForField(activeField);
            multiline = isMultilineField(activeField);
            fontSize = 24;
            activeScrollX = activeField == 1 ? &rowsScrollX :
                            activeField == 2 ? &colsScrollX :
                            activeField == 3 ? &gridScrollX :
                            activeField == 4 ? &costScrollX : &playbackStepScrollX;
            activeScrollY = activeField == 1 ? &rowsScrollY :
                            activeField == 2 ? &colsScrollY :
                            activeField == 3 ? &gridScrollY :
                            activeField == 4 ? &costScrollY : &playbackStepScrollY;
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
