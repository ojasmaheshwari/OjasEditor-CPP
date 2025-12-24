#include "MainFrame.h"
#include "Debug.h"
#include <wx/wx.h>
#include <wx/textfile.h>
#include <fstream>

MainFrame::MainFrame()
    : d_MainFrame(nullptr, wxID_ANY, "Ojas Editor")
{
    ConfigureEditor();
}

void MainFrame::ConfigureEditor() {
    d_MainStyledEditor->SetLexer(wxSTC_LEX_CPP);

    d_MainStyledEditor->SetKeyWords(0,
    "int float double char void bool "
    "if else for while do switch case break "
    "class struct public private protected "
    "return const static virtual override"
    );

    font = wxFont(10, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
    d_MainStyledEditor->StyleSetFont(wxSTC_STYLE_DEFAULT, font);

    d_MainStyledEditor->StyleClearAll();

    d_MainStyledEditor->StyleSetForeground(wxSTC_C_COMMENT, wxColour(0, 128, 0));
    d_MainStyledEditor->StyleSetForeground(wxSTC_C_COMMENTLINE, wxColour(0, 128, 0));
    d_MainStyledEditor->StyleSetForeground(wxSTC_C_COMMENTDOC, wxColour(0, 128, 0));

    d_MainStyledEditor->StyleSetForeground(wxSTC_C_NUMBER, wxColour(0, 0, 255));
    d_MainStyledEditor->StyleSetForeground(wxSTC_C_STRING, wxColour(163, 21, 21));
    d_MainStyledEditor->StyleSetForeground(wxSTC_C_CHARACTER, wxColour(163, 21, 21));

    d_MainStyledEditor->StyleSetForeground(wxSTC_C_WORD, wxColour(0, 0, 255));
    d_MainStyledEditor->StyleSetBold(wxSTC_C_WORD, true);

    d_MainStyledEditor->StyleSetForeground(wxSTC_C_PREPROCESSOR, wxColour(128, 0, 128));
    d_MainStyledEditor->StyleSetForeground(wxSTC_C_OPERATOR, wxColour(0, 0, 0));
    d_MainStyledEditor->StyleSetForeground(wxSTC_C_IDENTIFIER, wxColour(0, 0, 0));

    d_MainStyledEditor->SetTabWidth(4);
    d_MainStyledEditor->SetUseTabs(false);

    d_MainStyledEditor->SetMarginType(0, wxSTC_MARGIN_NUMBER);
    d_MainStyledEditor->SetMarginWidth(0, 40);

    d_MainStyledEditor->SetWrapMode(wxSTC_WRAP_NONE);

    d_MainStyledEditor->SetCaretLineVisible(true);
    d_MainStyledEditor->SetCaretLineBackground(wxColour(240, 240, 240));
}

void MainFrame::SetLanguageFeatures() {
    // Extract language extension
    Extension extension = currentFile->GetExtension();

    switch (extension)
    {
    case Extension::cpp: 
        LOG("Setting CPP as the language");
        d_MainStyledEditor->SetLexer(wxSTC_LEX_CPP);
        d_MainStyledEditor->SetKeyWords(0,
            "int float double char void bool "
            "if else for while do switch case break "
            "class struct public private protected "
            "return const static virtual override"
        );
        break;

    case Extension::java:
        LOG("Setting Java as the language");
        d_MainStyledEditor->SetLexer(wxSTC_LEX_CPP);    // There isn't a separate builtin lexer for java
        d_MainStyledEditor->SetKeyWords(0,
            "abstract assert boolean break byte case catch char class const "
            "continue default do double else enum extends final finally float "
            "for goto if implements import instanceof int interface long native "
            "new package private protected public return short static strictfp "
            "super switch synchronized this throw throws transient try void "
            "volatile while"
        );
        break;
    
    case Extension::python:
        LOG("Setting Python as the language");
        d_MainStyledEditor->SetLexer(wxSTC_LEX_PYTHON);
        d_MainStyledEditor->SetKeyWords(0,
            "False None True and as assert break class continue def del elif else "
            "except finally for from global if import in is lambda nonlocal not "
            "or pass raise return try while with yield"
        );

    default:
        LOG("Unknown file extension");
        break;
    }
}

void MainFrame::LoadFileIntoEditor(wxString &path) {
    const int BUFFER_SIZE = 64 * 1024;   // 64 KB

    std::ifstream file(path, std::ios::binary);
    if (!file) {
        LOG("Failed to open file");
        wxMessageBox("Failed to open file", "Error", wxICON_ERROR);
        return;
    }

    char buffer[BUFFER_SIZE];

    while (file.read(buffer, BUFFER_SIZE)) {
        std::size_t bytesRead = file.gcount();
        InsertIntoEditor(buffer, bytesRead);
    }

    // Handle last partial read
    std::size_t bytesRead = file.gcount();
    if (bytesRead > 0) {
        InsertIntoEditor(buffer, bytesRead);
    }

    // Add syntax highlighting acc. to language
    SetLanguageFeatures();
}

void MainFrame::InsertIntoEditor(const char* text, std::size_t len) {
    d_MainStyledEditor->AddTextRaw(text, len);
}

void MainFrame::RefreshEditorSettings() {
    d_MainStyledEditor->StyleSetFont(wxSTC_STYLE_DEFAULT, font);
}

MainFrame::~MainFrame() {
    if (currentFileHandle.is_open()) {
        currentFileHandle.close();
    }
}

// Event Listener Definitions

void MainFrame::OnAbout(wxCommandEvent &event) {
    LOG("About clicked");
    wxMessageBox("A code editor for cracked programmers made by a cracked programmer",
                "About Ojas Editor", wxOK | wxICON_INFORMATION);
}

void MainFrame::OnExit(wxCommandEvent &event) {
    LOG("Exit clicked");
    Close(true);
}

void MainFrame::OnOpen(wxCommandEvent &event) {
    LOG("Open clicked");

    wxFileDialog openFileDialog(
        this,
        "Open file",
        "",
        "",
        "All files (*.*)|*.*",
        wxFD_OPEN | wxFD_FILE_MUST_EXIST
    );

    if (openFileDialog.ShowModal() == wxID_CANCEL) {
        LOG("Failed to open file dialog");
        return;
    }

    auto path = openFileDialog.GetPath();

    currentFile = new EditorFile(static_cast<std::string>(path.mb_str()));

    d_StatusBar->SetStatusText(path);

    // Clear current text in the editor first
    d_MainStyledEditor->ClearAll();

    LoadFileIntoEditor(path);
}

void MainFrame::OnSaveAs(wxCommandEvent &event) {
    wxFileDialog saveFileDialog(
        this,
        "Save file",
        "",
        "",
        "All files (*.*)|*.*",
        wxFD_SAVE | wxFD_OVERWRITE_PROMPT
    );

    if (saveFileDialog.ShowModal() == wxID_OK) {
        wxString path = saveFileDialog.GetPath();

        currentFile = new EditorFile(static_cast<std::string>(path.mb_str()));
        std::string content = static_cast<std::string>(d_MainStyledEditor->GetText().mb_str());
        currentFile->Write(content);

        std::string message = "Saved " + currentFile->GetFilePath();
        wxString str = wxString::FromUTF8(message.c_str());
        d_StatusBar->SetStatusText(str);
    }
}

void MainFrame::OnSave(wxCommandEvent &event) {
    if (currentFile == nullptr) {
        // New file, forward to OnSaveAs
        OnSaveAs(event);
        return;
    }

    std::string content = static_cast<std::string>(d_MainStyledEditor->GetText().mb_str());

    currentFile->Write(content);

    std::string message = "Saved " + currentFile->GetFilePath();
    wxString str = wxString::FromUTF8(message.c_str());
    d_StatusBar->SetStatusText(str);
}

void MainFrame::OnZoomIn(wxCommandEvent &event) {
    LOG("Zooming In");

    d_MainStyledEditor->ZoomIn();
}

void MainFrame::OnZoomOut(wxCommandEvent &event) {
    LOG("Zooming Out");

    d_MainStyledEditor->ZoomOut();
}

void MainFrame::OnNewFile(wxCommandEvent &event) {
    LOG("New file");
}