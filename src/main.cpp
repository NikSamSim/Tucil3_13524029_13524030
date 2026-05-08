#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "headers/Reader.hpp"
#include "headers/PathFinder.hpp"
#include "headers/BestFirstSearch.hpp"
#include "headers/Heuristic.hpp"
using namespace std;

void simulate_and_get_states(const Board& b, const string& path, vector<pair<int, int>>& positions) {
    int cx = b.start_x;
    int cy = b.start_y;
    positions.push_back({cx, cy}); 
    
    for (char dir : path) {
        int dx = 0, dy = 0;
        if (dir == 'U') dy = -1;
        else if (dir == 'D') dy = 1;
        else if (dir == 'L') dx = -1;
        else if (dir == 'R') dx = 1;

        while (true) {
            int nx = cx + dx;
            int ny = cy + dy;
            if (nx < 0 || nx >= b.cols || ny < 0 || ny >= b.rows) break;
            
            char cell = b.grid[ny][nx];
            if (cell == 'X' || cell == 'L') break;
            
            cx = nx;
            cy = ny;
        }
        positions.push_back({cx, cy});
    }
}

void print_board_at(const Board& b, int px, int py, ostream& out = cout) {
    for (int i = 0; i < b.rows; ++i) {
        string row = b.grid[i];
        
        if (i == b.start_y) {
            size_t z_pos = row.find('Z');
            if (z_pos != string::npos) {
                row[z_pos] = '*'; 
            }
        }
        if (i == py) {
            row[px] = 'Z';
        }
        out << row << "\n";
    }
}

int main() {
    string filepath, algo_str, heuristic_str;
    
    cout << ">> Masukan file input :\n";
    cin >> filepath;
    
    Board board;
    try {
        Reader reader(filepath);
        board = reader.loadBoard();
    } catch (const exception& e) {
        cout << "Error: " << e.what() << "\n";
        return 1;
    }

    cout << ">> Algoritma apa yang anda pilih? (UCS/GBFS/A*)\n";
    cin >> algo_str;
    
    AlgoType type = AlgoType::ASTAR;
    if (algo_str == "UCS") type = AlgoType::UCS;
    else if (algo_str == "GBFS") type = AlgoType::GBFS;
    else if (algo_str == "A*") type = AlgoType::ASTAR;
    
    // 3. Input Heuristic (Jika bukan UCS)
    if (type != AlgoType::UCS) {
        cout << ">> Heuristic apa yang anda pilih? (H1/H2/H3)\n";
        cin >> heuristic_str;
    }

    Manhattan manhattan;

    Pathfinder* solver = nullptr;

    if (algo_str == "UCS") {
        solver = new UCS();
    }
    else if (algo_str == "GBFS") {
        solver = new GBFS(&manhattan);
    }
    else if (algo_str == "A*") {
        solver = new AStar(&manhattan);
    }

    PathResult result = solver->solve(board);

    cout << "Solusi Yang Ditemukan : " << result.path << "\n";
    cout << "Cost dari Solusi : " << result.total_cost << "\n\n";

    vector<pair<int, int>> positions;
    simulate_and_get_states(board, result.path, positions);

    cout << "Initial\n";
    print_board_at(board, positions[0].first, positions[0].second);
    cout << "\n";

    for (size_t i = 1; i < positions.size(); ++i) {
        cout << "Step " << i << " : " << result.path[i-1] << "\n";
        print_board_at(board, positions[i].first, positions[i].second);
        cout << "\n";
    }

    cout << ">> Waktu eksekusi: " << result.time_ms << " ms\n";
    cout << ">> Banyak iterasi yang dilakukan: " << result.iterations << " iterasi\n";

    cout << ">> Apakah Anda ingin melakukan playback? (Ya/Tidak) :\n";
    string do_playback;
    cin >> do_playback;
    
    if (do_playback == "Ya" || do_playback == "ya") {
        cout << ">> Pada step berapa anda ingin melakukan playback :\n";
        int step;
        cin >> step;
        if (step >= 0 && step <= (int)result.path.length()) {
            cout << "\n";
            if (step == 0) cout << "Initial\n";
            else cout << "Step " << step << " : " << result.path[step-1] << "\n";
            print_board_at(board, positions[step].first, positions[step].second);
            cout << "\n";
        } else {
            cout << "Step tidak valid.\n";
        }
    }

    cout << ">> Apakah Anda ingin menyimpan solusi? (Ya/Tidak) :\n";
    string do_save;
    cin >> do_save;
    
    if (do_save == "Ya" || do_save == "ya") {
        string save_path = "solusi.txt"; 
        ofstream out(save_path);
        
        out << "Solusi Yang Ditemukan : " << result.path << "\n";
        out << "Cost dari Solusi : " << result.total_cost << "\n\n";
        out << "Initial\n";
        print_board_at(board, positions[0].first, positions[0].second, out);
        out << "\n";
        for (size_t i = 1; i < positions.size(); ++i) {
            out << "Step " << i << " : " << result.path[i-1] << "\n";
            print_board_at(board, positions[i].first, positions[i].second, out);
            out << "\n";
        }
        cout << ">> Solusi disimpan pada " << save_path << "\n";
    }

    return 0;
}