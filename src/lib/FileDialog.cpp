#include "../headers/FileDialog.hpp"

#include <array>
#include <cstdio>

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

static std::string runDialogCommand(const char* command) {
    std::array<char, 512> buffer{};
    std::string output;

    FILE* pipe = popen(command, "r");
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
#endif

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
