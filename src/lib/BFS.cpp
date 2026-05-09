#include "../headers/BFS.hpp"

PathResult BFS::solve(const Board& board) {
    auto start_time = std::chrono::high_resolution_clock::now();
    PathResult result = {false, "", 0, 0, 0};

    int initial_next_num = (board.max_target_number == -1) ? 1 : 0;
    State start_state(board.start_x, board.start_y, initial_next_num, 0,0,0, "");

    std::queue<State> q;
    std::unordered_set<State, StateHash> visited;
    visited.insert(start_state);
    q.push(start_state);

    const char directions[] = {'U', 'D', 'L', 'R'};

    while (!q.empty()) {
        State current = q.front();
        q.pop();
        result.iterations++;

        if (foundSolution(board, current)) {
            result.success = true;
            result.path = current.path;
            result.total_cost = current.real_cost;
            break;
        }

        for (char dir : directions) {
            State next_state(-1, -1, -1, 0, 0, 0, "");

            if (slide(board, current, dir, next_state)) {
                // kalau ga ada
                if (visited.find(next_state) == visited.end()) {
                    visited.insert(next_state);
                    q.push(next_state);
                }
            }
        }
    }
    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> ms_double = end_time - start_time;
    result.time_ms = ms_double.count();
    return result;
}