#include "../headers/BestFirstSearch.hpp"

PathResult GBFS::solve(const Board& board) {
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
    
    start_state.h_cost = heuristic_->calculate(board, start_state.x, start_state.y, start_state.next_number, board.number_coords);
    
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

                next_state.h_cost = heuristic_->calculate(board, next_state.x, next_state.y, next_state.next_number, board.number_coords);
                next_state.g_cost = 0; // f(n) = 0 + h(n)

                // Cek apakah state ini memberikan g_cost yang lebih baik
                // (Untuk GBFS, g_cost diset 0, sehingga hanya mengecek apakah pernah divisit saja)
                int check_cost = result.iterations;
                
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