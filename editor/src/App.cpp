#include "App.h"

bool App::OnInit()
{
    mainFrame = new MainFrame;
    mainFrame->Show();

    SetTopWindow(mainFrame);

    return true;
}