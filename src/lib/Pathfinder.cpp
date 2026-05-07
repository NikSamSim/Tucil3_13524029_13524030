#include "Pathfinder.hpp"

#include <queue>
#include <chrono>
#include <cmath>
#include <climits>
#include <iostream>

void Pathfinder::initialize(const Board& board) {
    number_coords.assign(10, {-1, -1});
    for (int i = 0; i < board.rows; ++i) {
        for (int j = 0; j < board.cols; ++j) {
            char c = board.grid[i][j];
            if (c >= '0' && c <= '9') {
                number_coords[c - '0'] = {j, i};
            }
        }
    }
}

int Pathfinder::calculate_heuristic(const Board& board, int x, int y, int next_number) {
    int target_x, target_y;
    if (next_number <= board.max_target_number) {
        target_x = number_coords[next_number].first;
        target_y = number_coords[next_number].second;
    } 
    else {
        target_x = board.goal_x;
        target_y = board.goal_y;
    }
    return std::abs(x - target_x) + std::abs(y - target_y);
}

bool Pathfinder::slide(const Board& board, const State& current, char dir, State& next_state) {
    int dx = 0, dy = 0;
    if (dir == 'U') dy = -1;
    else if (dir == 'D') dy = 1;
    else if (dir == 'L') dx = -1;
    else if (dir == 'R') dx = 1;

    int cx = current.x;
    int cy = current.y;
    int cnum = current.next_number;

    int c_gcost = current.g_cost;
    int c_realcost = current.real_cost;
    bool moved = false;

    while (true) {
        int nx = cx + dx;
        int ny = cy + dy;

        // Keluar batas
        if (nx < 0 || nx >= board.cols || ny < 0 || ny >= board.rows) return false; 

        char cell = board.grid[ny][nx];

        // Berhenti tepat sebelum batu
        if (cell == 'X') break; 

        // Lava
        if (cell == 'L') return false;

        // Tile yang valid, hitung cost-nya
        c_gcost += board.costs[ny][nx];
        c_realcost += board.costs[ny][nx];
        cx = nx;
        cy = ny;
        moved = true;

        // Cek Angka 
        if (cell >= '0' && cell <= '9') {
            int num_val = cell - '0';
            if (num_val == cnum) {
                cnum++; 
            }
            // injak angka yang lebih besar
            else if (num_val > cnum) {
                return false;
            }
        }
    }

    // Tertahan tembok sejak awal
    if (!moved) return false;

    next_state = State(cx, cy, cnum, c_gcost, 0, c_realcost, current.path + dir);
    return true;
}

PathResult Pathfinder::solve(const Board& board, AlgoType type) {
    initialize(board);

    auto start_time = std::chrono::high_resolution_clock::now();
    PathResult result = {false, "", 0, 0, 0};

    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    
    //  best_g [y][x][next_number] untuk menyimpan cost terkecil
    int num_states = std::max(1, board.max_target_number + 2);
    std::vector<std::vector<std::vector<int>>> best_g(
        board.rows, std::vector<std::vector<int>>(board.cols, std::vector<int>(num_states, INT_MAX))
    );

    // Inisialisasi state awal
    int initial_next_num = (board.max_target_number == -1) ? 1 : 0;
    State start_state(board.start_x, board.start_y, initial_next_num, 0, 0, 0, "");
    
    if (type == AlgoType::ASTAR || type == AlgoType::GBFS) {
        start_state.h_cost = calculate_heuristic(board, start_state.x, start_state.y, start_state.next_number);
    }
    
    pq.push(start_state);
    best_g[start_state.y][start_state.x][start_state.next_number] = 0;

    const char directions[] = {'U', 'D', 'L', 'R'};

    while (!pq.empty()) {
        State current = pq.top();
        pq.pop();
        result.iterations++;

        if (current.x == board.goal_x && current.y == board.goal_y && current.next_number > board.max_target_number) {
            result.success = true;
            result.path = current.path;
            result.total_cost = current.real_cost;
            break;
        }

        for (char dir : directions) {
            State next_state(-1, -1, -1, 0, 0, 0, "");
            
            if (slide(board, current, dir, next_state)) {
                
                // Konfigurasi f(n) dan h(n) berdasarkan algoritma
                if (type == AlgoType::UCS) {
                    next_state.h_cost = 0; // f(n) = g(n) + 0
                } 
                else if (type == AlgoType::GBFS) {
                    next_state.h_cost = calculate_heuristic(board, next_state.x, next_state.y, next_state.next_number);
                    next_state.g_cost = 0; // f(n) = 0 + h(n)
                } 
                else if (type == AlgoType::ASTAR) {
                    next_state.h_cost = calculate_heuristic(board, next_state.x, next_state.y, next_state.next_number);
                    // f(n) = g(n) + h(n)
                }

                // Cek apakah state ini memberikan g_cost yang lebih baik
                // (Untuk GBFS, g_cost diset 0, sehingga hanya mengecek apakah pernah divisit saja)
                int check_cost = (type == AlgoType::GBFS) ? result.iterations : next_state.real_cost;
                
                if (check_cost < best_g[next_state.y][next_state.x][next_state.next_number]) {
                    best_g[next_state.y][next_state.x][next_state.next_number] = check_cost;
                    pq.push(next_state);
                }
            }
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    
    std::chrono::duration<double, std::milli> ms_double = end_time - start_time;
    result.time_ms = ms_double.count();

    return result;
}