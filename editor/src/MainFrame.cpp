#include "MainFrame.h"
#include "Debug.h"
#include <wx/wx.h>
#include <wx/textfile.h>
#include <fstream>

#include "EditorPage.h"

MainFrame::MainFrame()
    : d_MainFrame(nullptr, wxID_ANY, "Ojas Editor")
{
    ConfigureNotebook();
}

void MainFrame::ConfigureNotebook() {
    EditorPage *page = new EditorPage(this);
    d_Notebook->AddPage(page, "Untitled", true);
}

void MainFrame::SetLanguageFeatures() {
    auto editor = dynamic_cast<EditorPage*>(d_Notebook->GetCurrentPage());

    Extension extension = editor->GetFile()->GetExtension();

    switch (extension)
    {
    case Extension::cpp: 
        LOG("Setting CPP as the language");
        editor->SetLexer(wxSTC_LEX_CPP);
        editor->SetKeyWords(0,
            "int float double char void bool "
            "if else for while do switch case break "
            "class struct public private protected "
            "return const static virtual override"
        );
        break;

    case Extension::java:
        LOG("Setting Java as the language");
        editor->SetLexer(wxSTC_LEX_CPP);    // There isn't a separate builtin lexer for java
        editor->SetKeyWords(0,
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
        editor->SetLexer(wxSTC_LEX_PYTHON);
        editor->SetKeyWords(0,
            "False None True and as assert break class continue def del elif else "
            "except finally for from global if import in is lambda nonlocal not "
            "or pass raise return try while with yield"
        );
        break;

    default:
        LOG("Unknown file extension");
        break;
    }
}

void MainFrame::LoadFileIntoEditor(const wxString &path) {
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
    auto editor = dynamic_cast<EditorPage*>(d_Notebook->GetCurrentPage());
    editor->AddTextRaw(text, len);
}

MainFrame::~MainFrame() {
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

    d_StatusBar->SetStatusText(path);

    // Clear current text in the editor first
    EditorPage *page = new EditorPage(this, new EditorFile(static_cast<std::string>(path.mb_str())));
    assert(page->GetFile());
    d_Notebook->AddPage(page, page->GetFile()->GetFilePath(), true);

    LoadFileIntoEditor(page->GetFile()->GetFilePath());
}

void MainFrame::OnSaveAs(wxCommandEvent &event) {
    auto currentPage = dynamic_cast<EditorPage*>(d_Notebook->GetCurrentPage());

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

        currentPage->SetFile(new EditorFile(static_cast<std::string>(path.mb_str())));
        std::string content = static_cast<std::string>(currentPage->GetText().mb_str());
        currentPage->GetFile()->Write(content);
				d_Notebook->SetPageText(d_Notebook->GetPageIndex(currentPage), path);

				SetLanguageFeatures();

        std::string message = "Saved " + currentPage->GetFile()->GetFilePath();
        wxString str = wxString::FromUTF8(message.c_str());
        d_StatusBar->SetStatusText(str);
    }
}

void MainFrame::OnSave(wxCommandEvent &event) {
    auto currentPage = dynamic_cast<EditorPage*>(d_Notebook->GetCurrentPage());

    if (currentPage->GetFile() == nullptr) {
        // New file, forward to OnSaveAs
        OnSaveAs(event);
        return;
    }

    std::string content = static_cast<std::string>(currentPage->GetText().mb_str());

    currentPage->GetFile()->Write(content);

    std::string message = "Saved " + currentPage->GetFile()->GetFilePath();
    wxString str = wxString::FromUTF8(message.c_str());
    d_StatusBar->SetStatusText(str);
}

void MainFrame::OnZoomIn(wxCommandEvent &event) {
    auto editor = dynamic_cast<wxStyledTextCtrl*>(d_Notebook->GetCurrentPage());
    LOG("Zooming In");

    editor->ZoomIn();
}

void MainFrame::OnZoomOut(wxCommandEvent &event) {
    auto editor = dynamic_cast<wxStyledTextCtrl*>(d_Notebook->GetCurrentPage());
    LOG("Zooming Out");

    editor->ZoomOut();
}

void MainFrame::OnNewFile(wxCommandEvent &event) {
    LOG("New file");
}
