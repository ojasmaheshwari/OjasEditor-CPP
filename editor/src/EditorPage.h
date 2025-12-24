#pragma once

#include <wx/stc/stc.h>
#include "EditorFile.h"

class EditorPage : public wxStyledTextCtrl {
private:
    EditorFile *m_file = nullptr;

    void configure();
public:
    EditorPage(wxWindow *parent);
    EditorPage(wxWindow *parent, EditorFile *file);

    void SetFile(EditorFile *file);
    EditorFile* GetFile() const;
};