#include "../headers/FileDialog.hpp"

#include <array>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#if defined(_WIN32)
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
    #include <commdlg.h>
#endif

#if defined(__linux__)
static std::string trimLineBreaks(std::string text) {
    while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) {
        text.pop_back();
    }

    return text;
}

static std::string runDialogCommand(const std::string& command) {
    std::array<char, 512> buffer{};
    std::string output;

    FILE* pipe = popen(command.c_str(), "r");
    if (pipe == nullptr) {
        return "";
    }

    while (fgets(buffer.data(), (int)buffer.size(), pipe) != nullptr) {
        output += buffer.data();
    }

    int status = pclose(pipe);
    if (status != 0) {
        return "";
    }

    return trimLineBreaks(output);
}

static std::string shellQuote(const std::string& text) {
    std::string quoted = "'";
    for (char c : text) {
        if (c == '\'') {
            quoted += "'\\''";
        } else {
            quoted += c;
        }
    }
    quoted += "'";
    return quoted;
}
#endif

static std::string forceTxtExtension(std::string filePath) {
    if (filePath.empty()) {
        return filePath;
    }

    size_t slash = filePath.find_last_of("/\\");
    size_t dot = filePath.find_last_of('.');
    size_t nameStart = slash == std::string::npos ? 0 : slash + 1;

    if (dot != std::string::npos && dot >= nameStart) {
        filePath = filePath.substr(0, dot);
    }

    filePath += ".txt";
    return filePath;
}

std::string openTextFileDialogNative() {
#if defined(_WIN32)
    char fileName[MAX_PATH] = "";

    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Text Files (*.txt)\0*.txt\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn)) {
        return fileName;
    }
#elif defined(__linux__)
    const char* commands[] = {
        "command -v zenity >/dev/null 2>&1 && zenity --file-selection --title='Unggah .txt' --file-filter='Text files (*.txt) | *.txt'",
        "command -v kdialog >/dev/null 2>&1 && kdialog --getopenfilename . '*.txt|Text files (*.txt)'",
        "command -v yad >/dev/null 2>&1 && yad --file-selection --title='Unggah .txt' --file-filter='Text files (*.txt) | *.txt'"
    };

    for (const char* command : commands) {
        std::string filePath = runDialogCommand(command);
        if (!filePath.empty()) {
            return filePath;
        }
    }
#endif

    return "";
}

std::string saveTextFileDialogNative(const std::string& defaultFileName) {
    std::string safeDefault = defaultFileName.empty() ? "solusi.txt" : forceTxtExtension(defaultFileName);

#if defined(_WIN32)
    char fileName[MAX_PATH] = "";
    std::snprintf(fileName, sizeof(fileName), "%s", safeDefault.c_str());

    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Text Files (*.txt)\0*.txt\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrDefExt = "txt";
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR;

    if (GetSaveFileNameA(&ofn)) {
        return forceTxtExtension(fileName);
    }
#elif defined(__linux__)
    std::string quotedDefault = shellQuote(safeDefault);
    std::vector<std::string> commands = {
        "command -v zenity >/dev/null 2>&1 && zenity --file-selection --save --confirm-overwrite --title='Simpan solusi' --filename=" + quotedDefault + " --file-filter='Text files (*.txt) | *.txt'",
        "command -v kdialog >/dev/null 2>&1 && kdialog --getsavefilename " + quotedDefault + " '*.txt|Text files (*.txt)'",
        "command -v yad >/dev/null 2>&1 && yad --file-selection --save --confirm-overwrite --title='Simpan solusi' --filename=" + quotedDefault + " --file-filter='Text files (*.txt) | *.txt'"
    };

    for (const std::string& command : commands) {
        std::string filePath = runDialogCommand(command);
        if (!filePath.empty()) {
            return forceTxtExtension(filePath);
        }
    }
#endif

    return "";
}
