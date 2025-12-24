#include "EditorPage.h"

EditorPage::EditorPage(wxWindow *parent)
: wxStyledTextCtrl(parent, wxID_ANY)
{
    configure();
}

void EditorPage::SetFile(EditorFile *file) { m_file = file; }
EditorFile* EditorPage::GetFile() const { return m_file; }

void EditorPage::configure() {
    this->StyleSetFont(wxSTC_STYLE_DEFAULT, wxFont(10, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));

    this->StyleClearAll();

    /*
        This won't syntax highlight as it is until a lexer has been set.
        This is so that whenever a language is set and its lexer has been set,
        the highlighting should take place
    */
    this->StyleSetForeground(wxSTC_C_COMMENT, wxColour(0, 128, 0));
    this->StyleSetForeground(wxSTC_C_COMMENTLINE, wxColour(0, 128, 0));
    this->StyleSetForeground(wxSTC_C_COMMENTDOC, wxColour(0, 128, 0));

    this->StyleSetForeground(wxSTC_C_NUMBER, wxColour(0, 0, 255));
    this->StyleSetForeground(wxSTC_C_STRING, wxColour(163, 21, 21));
    this->StyleSetForeground(wxSTC_C_CHARACTER, wxColour(163, 21, 21));

    this->StyleSetForeground(wxSTC_C_WORD, wxColour(0, 0, 255));
    this->StyleSetBold(wxSTC_C_WORD, true);

    this->StyleSetForeground(wxSTC_C_PREPROCESSOR, wxColour(128, 0, 128));
    this->StyleSetForeground(wxSTC_C_OPERATOR, wxColour(0, 0, 0));
    this->StyleSetForeground(wxSTC_C_IDENTIFIER, wxColour(0, 0, 0));

    this->SetTabWidth(4);
    this->SetUseTabs(false);

    this->SetMarginType(0, wxSTC_MARGIN_NUMBER);
    this->SetMarginWidth(0, 40);

    this->SetWrapMode(wxSTC_WRAP_NONE);

    this->SetCaretLineVisible(true);
    this->SetCaretLineBackground(wxColour(240, 240, 240));
}

EditorPage::EditorPage(wxWindow *parent, EditorFile *file)
: wxStyledTextCtrl(parent, wxID_ANY), m_file(file)
{
    configure();
}