#pragma once

#include "Design.h"
#include "EditorFile.h"
#include <fstream>

class MainFrame : public d_MainFrame {
private:
    EditorFile *currentFile = nullptr;
    std::ofstream currentFileHandle;
    wxFont font;

public:
    MainFrame();
    ~MainFrame();

    void ConfigureEditor();
    void SetLanguageFeatures();
    void RefreshEditorSettings();

    void LoadFileIntoEditor(wxString &path);
    void InsertIntoEditor(const char* text, std::size_t len);

    void OnExit(wxCommandEvent &event) override;
    void OnAbout(wxCommandEvent &event) override;
    void OnOpen(wxCommandEvent &event) override;
    void OnSave(wxCommandEvent &event) override;
    void OnZoomIn(wxCommandEvent &event) override;
    void OnZoomOut(wxCommandEvent &event) override;
    void OnNewFile(wxCommandEvent &event) override;
    void OnSaveAs(wxCommandEvent &event) override;
};