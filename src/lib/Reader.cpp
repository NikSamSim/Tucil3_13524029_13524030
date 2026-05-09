#include "../headers/Reader.hpp"
Reader::Reader(std::string filePath)
    : filePath_(filePath) {}


/* Input
Line 1                 : row col
Line 2 ... row + 1     : Keterangan board (grid)
Line row + 2 ... habis : Cost

Current implementation : mesti urutan line-nya sama si :V
*/
Board& Reader::loadBoard() {
    // open file board-nya
    std::ifstream file(filePath_);

    if (!file.is_open()) {
        throw std::runtime_error("Tidak dapat membuka file: " + filePath_);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    loadedBoard_ = loadBoardFromText(buffer.str());

    file.close();
    return loadedBoard_;
}

Board Reader::loadGUIBoard() {
    std::ifstream file(filePath_);

    if (!file.is_open()) {
        throw std::runtime_error("Tidak dapat membuka file: " + filePath_);
    }

    Board b; 
    std::string line;
    
    std::getline(file, line);
    std::stringstream line1stream(line);
    line1stream >> b.rows >> b.cols;

    int countRow = 0;
    while (countRow < b.rows && std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::string cleanedLine = "";
        for (char c : line) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                cleanedLine += c;
            }
        }

        if (cleanedLine.size() != (size_t)b.cols) {
            throw std::runtime_error("File input tidak valid\nTerdapat kolom tidak lengkap pada baris " + std::to_string(countRow + 1));
        }

        b.grid.push_back(cleanedLine);
        countRow++;
    }

    file.close();
    return b;
}

Board Reader::loadBoardFromText(const std::string& text) {
    std::stringstream file(text);

    // prep board
    Board b{};
    b.max_target_number = -1;

    std::string line1;
    if (!std::getline(file, line1)) {
        throw std::runtime_error("File input tidak valid\nFile kosong");
    }
    std::stringstream  line1stream(line1);
    if (!(line1stream >> b.rows >> b.cols)) {
        throw std::runtime_error("File input tidak valid\nBaris pertama harus berisi panjang dan lebar");
    }

    if (b.rows <= 0 || b.cols <= 0) {
        throw std::runtime_error("File input tidak valid\nUkuran papan tidak valid");
    }

    // std::cout << ("Rows: " + std::to_string(b->rows));
    // std::cout << ("Cols: " + std::to_string(b->cols));

    // Baca keterangan
    std::string line;
    int countRow = 0;
    bool foundStart = false;
    bool foundGoal = false;
    int countCol;


    // siapin coords
    b.number_coords.assign(10, {-1, -1});
    
    while (countRow < b.rows && std::getline(file, line)) {
        // std::cout << ("Line: "+ line + "\n");
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::string cleanedLine = "";
        countCol = 0;

        for (size_t i = 0; i < line.size(); i++) {
            if (std::isspace(static_cast<unsigned char>(line.at(i)))) {
                continue;
            }
            cleanedLine += line.at(i);
            countCol++;
            switch (line.at(i)) {
                case '0': case '1': case '2': case '3': case '4':
                case '5': case '6': case '7': case '8': case '9': {
                    int d = (int) line.at(i) - '0';
                    if (d > b.max_target_number)  b.max_target_number = d;
                    b.number_coords[d] = {(int)i, countCol};
                    break;
                }
                case 'O': {
                    if (!foundGoal) {
                        foundGoal = true;
                        b.goal_x = i;
                        b.goal_y = countRow;
                    } else {
                        throw std::runtime_error("File input tidak valid\nTerdapat > 1 tujuan akhir");
                    }
                }
                    break;
                case 'Z': {
                    if (!foundStart) {
                        foundStart =true;
                        b.start_x = i;
                        b.start_y = countRow;
                    } else {
                        throw std::runtime_error("File input tidak valid\nTerdapat > 1 tempat awal");
                    }
                }
                    break;
                case '*':case 'X': case 'L':
                    break;
                default:
                    throw std::runtime_error("File input tidak valid\nTerdapat simbol tidak dikenali");
            }
        }
        if (countCol != b.cols) {
            throw std::runtime_error("File input tidak valid\nTerdapat kolom yang tidak lengkap");
        }
        b.grid.push_back(cleanedLine);
        countRow++;
    }

    if (countRow != b.rows) {
        throw std::runtime_error("File input tidak valid\nJumlah baris representasi papan tidak lengkap");
    }

    if (!foundStart) {
        throw std::runtime_error("File input tidak valid\nTidak terdapat tempat awal");
    }

    if (!foundGoal) {
        throw std::runtime_error("File input tidak valid\nTidak terdapat tujuan akhir");
    }

    countRow = 0;
    while (std::getline(file, line) && countRow < b.rows) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // std::cout << ("Line: "+ line + "\n");
        std::stringstream ss(line);
        std::string token;
        std::vector<int> row;
        size_t countInputCol = 0;
        while (ss >> token) {
            try {
                int num = std::stoi(token);
                row.push_back(num);
            }
            catch(const std::exception& e) {
                throw std::runtime_error("File input tidak valid\nTerdapat simbol tidak dikenali");
            }
            
            countInputCol++;
        }
        if (countInputCol != (size_t) b.cols) {
            throw std::runtime_error("File input tidak valid\nTerdapat kolom yang tidak lengkap");
        }
        b.costs.push_back(row);


        countRow++;
    }

    if (countRow != b.rows) {
        throw std::runtime_error("File input tidak valid\nJumlah baris cost tidak lengkap");
    }

    return b;
}