#include "../headers/GUI.hpp"

#include <algorithm>
#include <iostream>

GUI::GUI() :
    animApiFrames(0), currentApiFrame(0), frameCounter(0), frameDelay(8),
    animPortalFrames(0), currentPortalFrame(0), portalFrameCounter(0), portalFrameDelay(8)
{}

GUI::~GUI() {
    UnloadTexture(baseTexture);
    UnloadTexture(backTexture);
    UnloadTexture(uploadButtonTexture);
    UnloadTexture(loadButtonTexture);
    UnloadTexture(astarButtonTexture);
    UnloadTexture(ucsButtonTexture);
    UnloadTexture(gbfsButtonTexture);
    UnloadTexture(bfsButtonTexture);
    UnloadTexture(manhattanButtonTexture);
    UnloadTexture(euclideanButtonTexture);
    UnloadTexture(chebyshevButtonTexture);
    UnloadTexture(processButtonTexture);
    UnloadTexture(checkButtonTexture);
    UnloadTexture(playButtonTexture);
    UnloadTexture(stopButtonTexture);
    UnloadTexture(backwardButtonTexture);
    UnloadTexture(forwardButtonTexture);
    UnloadTexture(saveButtonTexture);
    for (auto const& [key, texture] : textures) {
        UnloadTexture(texture);
    }
    UnloadImage(animApi);
    UnloadImage(animPortal);
    UnloadRenderTexture(target);
    CloseWindow();
}

void GUI::init() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT); 
    InitWindow(1280, 720, "Ice Sliding Puzzle Solver"); 
    SetWindowMinSize(640, 360); 
    target = LoadRenderTexture(VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);
}

void GUI::loadAssets() {
    baseTexture = LoadTexture("assets/es.png");
    backTexture = LoadTexture("assets/back.png");
    uploadButtonTexture = LoadTexture("assets/button/unggah_txt.png");
    loadButtonTexture = LoadTexture("assets/button/muat_masukan.png");
    astarButtonTexture = LoadTexture("assets/button/astar.png");
    ucsButtonTexture = LoadTexture("assets/button/ucs.png");
    gbfsButtonTexture = LoadTexture("assets/button/gbfs.png");
    bfsButtonTexture = LoadTexture("assets/button/bfs.png");
    manhattanButtonTexture = LoadTexture("assets/button/manhattan.png");
    euclideanButtonTexture = LoadTexture("assets/button/uclidean.png");
    chebyshevButtonTexture = LoadTexture("assets/button/chebyshef.png");
    processButtonTexture = LoadTexture("assets/button/proses.png");
    checkButtonTexture = LoadTexture("assets/button/centang.png");
    playButtonTexture = LoadTexture("assets/button/play.png");
    stopButtonTexture = LoadTexture("assets/button/stop.png");
    backwardButtonTexture = LoadTexture("assets/button/backward.png");
    forwardButtonTexture = LoadTexture("assets/button/forward.png");
    saveButtonTexture = LoadTexture("assets/button/save.png");
    
    textures['X'] = LoadTexture("assets/batu.png");
    textures['Z'] = LoadTexture("assets/aktor_normal.png");
    textures['S'] = LoadTexture("assets/aktor_sliding.png");
    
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

void GUI::drawBoard(Board& board) {
    handleInputs(board);
    updatePlaybackAnimation(board);

    if (animApiFrames > 1) { 
        frameCounter++;
        if (frameCounter >= frameDelay) {
            currentApiFrame++;
            if (currentApiFrame >= animApiFrames) currentApiFrame = 0;
            int nextFrameOffset = animApi.width * animApi.height * 4 * currentApiFrame;
            UpdateTexture(textures['L'], ((unsigned char *)animApi.data) + nextFrameOffset);
            frameCounter = 0;
        }
    }
    if (animPortalFrames > 1) { 
        portalFrameCounter++;
        if (portalFrameCounter >= portalFrameDelay) {
            currentPortalFrame++;
            if (currentPortalFrame >= animPortalFrames) currentPortalFrame = 0;
            int nextFrameOffset = animPortal.width * animPortal.height * 4 * currentPortalFrame;
            UpdateTexture(textures['O'], ((unsigned char *)animPortal.data) + nextFrameOffset);
            portalFrameCounter = 0;
        }
    }

    BeginTextureMode(target);
    ClearBackground(BLACK);

    DrawTexturePro(backTexture, {0,0,(float)backTexture.width, (float)backTexture.height}, 
                   {0,0, VIRTUAL_WIDTH, VIRTUAL_HEIGHT}, {0,0}, 0.0f, WHITE);

    drawInputBox(rowsRect, rowsInput, "", activeField == 1, false, rowsScrollX, rowsScrollY, rowsCursor);
    drawInputBox(colsRect, colsInput, "", activeField == 2, false, colsScrollX, colsScrollY, colsCursor);
    drawInputBox(gridRect, gridInput, "", activeField == 3, true, gridScrollX, gridScrollY, gridCursor);
    drawInputBox(costRect, costInput, "", activeField == 4, true, costScrollX, costScrollY, costCursor);
    drawInputBox(playbackStepInputRect, playbackStepInput, "", activeField == 5, false, playbackStepScrollX, playbackStepScrollY, playbackStepCursor);

    float mouseScale = std::min((float)GetScreenWidth()/VIRTUAL_WIDTH, (float)GetScreenHeight()/VIRTUAL_HEIGHT);
    Vector2 mouse = GetMousePosition();
    Vector2 virtualMouse = {
        (mouse.x - (GetScreenWidth() - (VIRTUAL_WIDTH * mouseScale)) * 0.5f) / mouseScale,
        (mouse.y - (GetScreenHeight() - (VIRTUAL_HEIGHT * mouseScale)) * 0.5f) / mouseScale
    };
    drawButton(uploadButtonTexture, uploadButtonRect, CheckCollisionPointRec(virtualMouse, uploadButtonRect));
    drawButton(loadButtonTexture, loadButtonRect, CheckCollisionPointRec(virtualMouse, loadButtonRect));
    bool boardLoaded = isBoardLoaded(board);
    bool heuristicEnabled = heuristicButtonsEnabled(board);
    bool processEnabled = processButtonEnabled(board);

    drawSelectableButton(astarButtonTexture, astarButtonRect, CheckCollisionPointRec(virtualMouse, astarButtonRect), boardLoaded, isAlgorithmSelected(SelectedAlgorithm::AStar));
    drawSelectableButton(ucsButtonTexture, ucsButtonRect, CheckCollisionPointRec(virtualMouse, ucsButtonRect), boardLoaded, isAlgorithmSelected(SelectedAlgorithm::UCS));
    drawSelectableButton(gbfsButtonTexture, gbfsButtonRect, CheckCollisionPointRec(virtualMouse, gbfsButtonRect), boardLoaded, isAlgorithmSelected(SelectedAlgorithm::GBFS));
    drawSelectableButton(bfsButtonTexture, bfsButtonRect, CheckCollisionPointRec(virtualMouse, bfsButtonRect), boardLoaded, isAlgorithmSelected(SelectedAlgorithm::BFS));
    drawSelectableButton(manhattanButtonTexture, manhattanButtonRect, CheckCollisionPointRec(virtualMouse, manhattanButtonRect), heuristicEnabled, isHeuristicSelected(SelectedHeuristic::Manhattan));
    drawSelectableButton(euclideanButtonTexture, euclideanButtonRect, CheckCollisionPointRec(virtualMouse, euclideanButtonRect), heuristicEnabled, isHeuristicSelected(SelectedHeuristic::Euclidean));
    drawSelectableButton(chebyshevButtonTexture, chebyshevButtonRect, CheckCollisionPointRec(virtualMouse, chebyshevButtonRect), heuristicEnabled, isHeuristicSelected(SelectedHeuristic::Chebyshev));
    drawSelectableButton(processButtonTexture, processButtonRect, CheckCollisionPointRec(virtualMouse, processButtonRect), processEnabled, false);
    drawSelectableButton(saveButtonTexture, saveButtonRect, CheckCollisionPointRec(virtualMouse, saveButtonRect), saveSolutionButtonEnabled(), false);
    drawSelectableButton(checkButtonTexture, playbackCheckButtonRect, CheckCollisionPointRec(virtualMouse, playbackCheckButtonRect), playbackCheckButtonEnabled(), false);
    drawPlaybackControls(virtualMouse);
    drawErrorMessage();
    drawSolutionResult();

    bool renderPlaybackBoard = playbackAvailable && playbackBaseBoard.rows > 0 && !playbackBaseBoard.grid.empty();
    const Board& renderBoard = renderPlaybackBoard ? playbackBaseBoard : board;

    if (renderBoard.rows > 0 && renderBoard.cols > 0 && !renderBoard.grid.empty()) {
        float boxX = 65.0f;       
        float boxY = 65.0f;       
        float boxSize = 950.0f;   

        float tileW = boxSize / renderBoard.cols;
        float tileH = boxSize / renderBoard.rows;
        float dynamicTileSize = (tileW < tileH) ? tileW : tileH;

        float mapWidth = renderBoard.cols * dynamicTileSize;
        float mapHeight = renderBoard.rows * dynamicTileSize;
        float mapStartX = boxX + (boxSize - mapWidth) / 2.0f;   
        float mapStartY = boxY + (boxSize - mapHeight) / 2.0f;
        int passedNumberLimit = -1;
        float actorGridX = (float)board.start_x;
        float actorGridY = (float)board.start_y;
        bool actorSliding = false;

        if (renderPlaybackBoard && !solutionPath.empty()) {
            int actorX = 0;
            int actorY = 0;
            int nextNumber = 0;

            if (getPlaybackPosition(currentPlaybackStep, actorX, actorY, &nextNumber)) {
                passedNumberLimit = nextNumber - 1;
                actorGridX = (float)actorX;
                actorGridY = (float)actorY;

                if (playbackAnimating) {
                    int direction = playbackReverse ? -1 : 1;
                    int targetStep = currentPlaybackStep + direction;
                    int targetX = 0;
                    int targetY = 0;

                    if (targetStep >= 0 && targetStep <= totalPlaybackSteps &&
                        getPlaybackPosition(targetStep, targetX, targetY)) {
                        float t = std::clamp(playbackTimer, 0.0f, 1.0f);
                        actorGridX = actorX + ((float)targetX - actorX) * t;
                        actorGridY = actorY + ((float)targetY - actorY) * t;
                        actorSliding = true;

                        int fromStep = std::min(currentPlaybackStep, targetStep);
                        int toStep = std::max(currentPlaybackStep, targetStep);
                        int fromX = 0;
                        int fromY = 0;
                        int toX = 0;
                        int toY = 0;
                        int visualNextNumber = 0;

                        if (getPlaybackPosition(fromStep, fromX, fromY, &visualNextNumber) &&
                            getPlaybackPosition(toStep, toX, toY)) {
                            int dx = (toX > fromX) ? 1 : (toX < fromX ? -1 : 0);
                            int dy = (toY > fromY) ? 1 : (toY < fromY ? -1 : 0);
                            int distance = std::abs(toX - fromX) + std::abs(toY - fromY);
                            float visualProgress = direction > 0 ? t : 1.0f - t;
                            float traveled = distance * visualProgress + 0.001f;

                            int cx = fromX;
                            int cy = fromY;
                            for (int dist = 1; dist <= distance && dist <= traveled; dist++) {
                                cx += dx;
                                cy += dy;
                                char cell = playbackBaseBoard.grid[cy][cx];
                                if (cell >= '0' && cell <= '9') {
                                    int num = cell - '0';
                                    if (num == visualNextNumber) {
                                        visualNextNumber++;
                                    } else if (num > visualNextNumber) {
                                        break;
                                    }
                                }
                            }

                            passedNumberLimit = visualNextNumber - 1;
                        }
                    }
                }
            }
        }

        for (size_t i = 0; i < renderBoard.grid.size(); i++) {
            for (size_t j = 0; j < renderBoard.grid[i].size(); j++) {
                float posX = mapStartX + (j * dynamicTileSize);
                float posY = mapStartY + (i * dynamicTileSize);
                Rectangle destRect = { posX, posY, dynamicTileSize, dynamicTileSize };
                
                DrawTexturePro(baseTexture, {0,0,(float)baseTexture.width, (float)baseTexture.height}, 
                               destRect, {0,0}, 0.0f, WHITE);
                
                char tile = renderBoard.grid[i][j];
                if (tile != '*' && tile != 'Z' && textures.count(tile)) {
                    bool passedNumberTile = tile >= '0' && tile <= '9' && (tile - '0') <= passedNumberLimit;
                    Color tileTint = passedNumberTile ? Color{ 95, 255, 145, 255 } : WHITE;
                    DrawTexturePro(textures[tile], {0,0,(float)textures[tile].width, (float)textures[tile].height}, 
                                   destRect, {0,0}, 0.0f, tileTint);
                }

                if (tile != 'L' && tile != 'X' && i < renderBoard.costs.size() && j < renderBoard.costs[i].size()) {
                    std::string costText = std::to_string(renderBoard.costs[i][j]);
                    int fontSize = std::max(12, (int)(dynamicTileSize * 0.18f));
                    float padding = std::max(4.0f, dynamicTileSize * 0.06f);
                    int textWidth = MeasureText(costText.c_str(), fontSize);
                    float textX = destRect.x + destRect.width - textWidth - padding;
                    float textY = destRect.y + destRect.height - fontSize - padding;

                    DrawText(costText.c_str(), (int)textX + 1, (int)textY + 1, fontSize, Fade(WHITE, 0.75f));
                    DrawText(costText.c_str(), (int)textX, (int)textY, fontSize, BLACK);
                }
            }
        }

        if (actorGridX >= 0.0f && actorGridX <= (float)(renderBoard.cols - 1) &&
            actorGridY >= 0.0f && actorGridY <= (float)(renderBoard.rows - 1)) {
            char actorKey = actorSliding ? 'S' : 'Z';
            if (textures.count(actorKey)) {
                Texture2D actorTexture = textures[actorKey];
                Rectangle actorRect = {
                    mapStartX + actorGridX * dynamicTileSize,
                    mapStartY + actorGridY * dynamicTileSize,
                    dynamicTileSize,
                    dynamicTileSize
                };
                DrawTexturePro(actorTexture, {0,0,(float)actorTexture.width, (float)actorTexture.height}, actorRect, {0,0}, 0.0f, WHITE);
            }
        }
    }
    
    EndTextureMode(); 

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
