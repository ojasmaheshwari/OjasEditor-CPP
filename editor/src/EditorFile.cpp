#include "EditorFile.h"
#include "Debug.h"

EditorFile::EditorFile(const std::string &filepath)
    : filepath(filepath)
{
}

Extension EditorFile::GetExtension() {
    auto extension = filepath.extension();

    LOG("Extension is " << extension);

    if (extension == ".cpp") {
        return Extension::cpp;
    } else if (extension == ".java") {
        return Extension::java;
    } else if (extension == ".py") {
        return Extension::python;
    } else {
        return Extension::unknown;
    }
}

std::string EditorFile::GetFilePath() {
    return filepath;
}

void EditorFile::Write(const std::string &content) {
    std::ofstream file;
    file.open(filepath);

    file << content;

    file.close();
}

EditorFile::~EditorFile() {
}