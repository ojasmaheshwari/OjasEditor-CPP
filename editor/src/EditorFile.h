#pragma once

#include <string>
#include <filesystem>
#include <fstream>

enum class Extension {
    cpp = 0, java, python, unknown
};

class EditorFile {
private:
    std::filesystem::path filepath;

public:
    EditorFile(const std::string& filepath);
    ~EditorFile();

    Extension GetExtension();
    std::string GetFilePath();

    void Write(const std::string &content);
};