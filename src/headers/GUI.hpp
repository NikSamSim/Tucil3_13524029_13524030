#pragma once
#include "Board.hpp"
#include <raylib.h>
#include <map>
#include <string>
#include <vector>

enum class SelectedAlgorithm {
    None,
    AStar,
    UCS,
    GBFS,
    BFS
};

enum class SelectedHeuristic {
    None,
    Manhattan,
    Euclidean,
    Chebyshev
};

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
    Texture2D astarButtonTexture;
    Texture2D ucsButtonTexture;
    Texture2D gbfsButtonTexture;
    Texture2D bfsButtonTexture;
    Texture2D manhattanButtonTexture;
    Texture2D euclideanButtonTexture;
    Texture2D chebyshevButtonTexture;
    Texture2D processButtonTexture;
    Texture2D checkButtonTexture;
    Texture2D playButtonTexture;
    Texture2D stopButtonTexture;
    Texture2D backwardButtonTexture;
    Texture2D forwardButtonTexture;
    Texture2D saveButtonTexture;
    std::map<char, Texture2D> textures; 
    
    // ANIMASI
    Image animApi;         
    int animApiFrames;     
    int currentApiFrame;   
    int frameCounter;   
    int frameDelay;      

    Image animPortal;         
    int animPortalFrames;     
    int currentPortalFrame; 
    int portalFrameCounter;
    int portalFrameDelay;    

    std::string rowsInput = "";
    std::string colsInput = "";
    std::string gridInput = "";
    std::string costInput = "";
    std::string errorMessage = "";
    std::string solutionText = "";
    std::string solutionCostText = "";
    std::string solutionIterationsText = "";
    std::string solutionTimeText = "";
    std::string solutionPlaybackText = "";
    std::string solutionPath = "";
    std::string playbackStepInput = "";
    size_t rowsCursor = 0;
    size_t colsCursor = 0;
    size_t gridCursor = 0;
    size_t costCursor = 0;
    size_t playbackStepCursor = 0;
    
    int activeField = 0;
    int framesCounter = 0; 
    int scrollbarDragField = 0;
    bool scrollbarDragHorizontal = false;
    float scrollbarDragOffset = 0.0f;
    int outputScrollbarDragField = 0;
    float outputScrollbarDragOffset = 0.0f;

    float rowsScrollX = 0;
    float rowsScrollY = 0;
    float colsScrollX = 0;
    float colsScrollY = 0;
    float gridScrollX = 0, gridScrollY = 0;
    float costScrollX = 0, costScrollY = 0;
    float playbackStepScrollX = 0, playbackStepScrollY = 0;
    float solutionScrollX = 0;
    float solutionCostScrollX = 0;
    float solutionIterationsScrollX = 0;
    float solutionTimeScrollX = 0;
    float solutionPlaybackScrollX = 0;

    SelectedAlgorithm selectedAlgorithm = SelectedAlgorithm::None;
    SelectedHeuristic selectedHeuristic = SelectedHeuristic::None;
    Board loadedBoard{};
    Board playbackBaseBoard{};
    bool loadedBoardReady = false;
    bool playbackAvailable = false;
    int totalPlaybackSteps = -1;
    int currentPlaybackStep = 0;
    bool playbackAnimating = false;
    bool playbackReverse = false;
    bool speedSliderDragging = false;
    int playbackSpeedIndex = 2;
    float playbackTimer = 0.0f;

    Rectangle rowsRect = { 1198, 113, 78, 43 };
    Rectangle colsRect = { 1395, 113, 78, 43 };
    Rectangle gridRect = { 1105, 197, 365, 120 };
    Rectangle costRect = { 1105, 367, 365, 120 };
    Rectangle uploadButtonRect = { 1105, 495, 365, 67 };
    Rectangle loadButtonRect = { 1105, 560, 365, 67 };
    Rectangle astarButtonRect = { 1530, 136, 158, 44 };
    Rectangle ucsButtonRect = { 1725, 136, 158, 44 };
    Rectangle gbfsButtonRect = { 1530, 195, 158, 44 };
    Rectangle bfsButtonRect = { 1725, 195, 158, 44 };
    Rectangle manhattanButtonRect = { 1584, 320, 246, 50 };
    Rectangle euclideanButtonRect = { 1584, 390, 246, 50 };
    Rectangle chebyshevButtonRect = { 1584, 460, 246, 50 };
    Rectangle processButtonRect = { 1542, 550, 330, 96 };
    Rectangle solutionOutputRect = { 1103, 801, 385, 38 };
    Rectangle costOutputRect = { 1103, 873, 385, 38 };
    Rectangle iterationsOutputRect = { 1103, 948, 385, 38 };
    Rectangle timeOutputRect = { 1103, 1020, 385, 38 };
    Rectangle playbackOutputRect = { 1715, 770, 160, 38 };
    Rectangle playbackStepInputRect = { 1774, 817, 60, 38 };
    Rectangle playbackCheckButtonRect = { 1846, 814, 50, 50 };
    Rectangle playbackBackwardButtonRect = { 1585, 930, 72, 62 };
    Rectangle playbackPlayStopButtonRect = { 1673, 930, 72, 62 };
    Rectangle playbackForwardButtonRect = { 1761, 930, 72, 62 };
    Rectangle playbackSpeedTrackRect = { 1580, 892, 230, 8 };
    Rectangle playbackReverseCheckboxRect = { 1825, 882, 28, 28 };
    Rectangle saveButtonRect = { 1530, 998, 365, 67 };

    const int RESULT_FONT_SIZE = 20;

    std::vector<std::string> splitLines(const std::string& text) const;
    std::string* inputForField(int field);
    size_t* cursorForField(int field);
    Rectangle rectForField(int field) const;
    const std::string* outputForField(int field) const;
    float* outputScrollForField(int field);
    Rectangle outputRectForField(int field) const;
    bool isMultilineField(int field) const;
    Rectangle getTextViewport(Rectangle rect, bool multiline) const;
    Rectangle getHorizontalScrollbar(Rectangle rect, bool multiline) const;
    Rectangle getVerticalScrollbar(Rectangle rect) const;
    Rectangle getOutputTextViewport(Rectangle rect) const;
    Rectangle getOutputHorizontalScrollbar(Rectangle rect) const;
    Rectangle getOutputHorizontalThumb(Rectangle rect, const std::string& text, int fontSize, float scrollX) const;
    Rectangle getHorizontalThumb(Rectangle rect, const std::string& text, int fontSize, bool multiline, float scrollX) const;
    Rectangle getVerticalThumb(Rectangle rect, const std::string& text, int fontSize, float scrollY) const;
    float measureMaxLineWidth(const std::string& text, int fontSize) const;
    float getOutputMaxScrollX(Rectangle rect, const std::string& text, int fontSize) const;
    float getMaxScrollX(Rectangle rect, const std::string& text, int fontSize, bool multiline) const;
    float getMaxScrollY(Rectangle rect, const std::string& text, int fontSize) const;
    bool isBoardLoaded(const Board& board) const;
    bool heuristicButtonsEnabled(const Board& board) const;
    bool processButtonEnabled(const Board& board) const;
    bool isAlgorithmSelected(SelectedAlgorithm algorithm) const;
    bool isHeuristicSelected(SelectedHeuristic heuristic) const;
    bool parsePlaybackStep(int& step) const;
    bool playbackCheckButtonEnabled() const;
    bool playbackPlayButtonEnabled() const;
    bool playbackBackwardButtonEnabled() const;
    bool playbackForwardButtonEnabled() const;
    bool saveSolutionButtonEnabled() const;
    bool buildPlaybackBoard(int step, Board& displayBoard) const;
    bool getPlaybackPosition(int step, int& x, int& y, int* nextNumber = nullptr) const;
    float playbackSpeedMultiplier() const;
    float speedSliderXForIndex(int index) const;
    int speedIndexFromPoint(float x) const;
    void setPlaybackStepInput(int step);
    void setPlaybackStep(Board& board, int step);
    void stepPlayback(Board& board, int delta);
    void applyPlaybackStep(Board& board);
    void updatePlaybackAnimation(Board& board);
    void clearSolutionResult();
    void clampScroll(Rectangle rect, const std::string& text, int fontSize, bool multiline, float& scrollX, float& scrollY) const;
    void keepCaretVisible(Rectangle rect, const std::string& text, size_t cursor, int fontSize, bool multiline, float& scrollX, float& scrollY) const;
    size_t getCursorFromPoint(Rectangle rect, const std::string& text, int fontSize, bool multiline, float scrollX, float scrollY, Vector2 point) const;
    void moveCursorVertical(const std::string& text, size_t& cursor, int direction) const;
    void drawScrollbars(Rectangle rect, const std::string& text, int fontSize, bool active, bool multiline, float scrollX, float scrollY);
    void drawInputBox(Rectangle rect, const std::string& text, const char* placeholder, bool active, bool multiline, float& scrollX, float& scrollY, size_t cursor);
    void drawOutputBox(Rectangle rect, const std::string& text, float& scrollX);
    void drawButton(Texture2D texture, Rectangle rect, bool hovered);
    void drawSelectableButton(Texture2D texture, Rectangle rect, bool hovered, bool enabled, bool selected);
    void drawPlaybackControls(Vector2 virtualMouse);
    void drawErrorMessage();
    void drawSolutionResult();
    void appendTextToActiveField(const std::string& text);
    void setManualInput(int rows, int cols, const std::string& gridText, const std::string& costText);
    bool tryParseManualInput(Board& board);
    void handleUploadTextFile();
    std::string buildSolutionSaveText() const;
    void handleSaveSolution();
    void runSelectedAlgorithm(Board& board);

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
