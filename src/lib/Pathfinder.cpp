#include "PathFinder.hpp"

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

bool Pathfinder::foundSolution(const Board& board, const State& state) {
    return state.x == board.goal_x && state.y == board.goal_y
            && state.next_number > board.max_target_number;

}
