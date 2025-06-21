#include "App.h"
#include "Utility.h"

wxIMPLEMENT_APP(App);

App::App() = default;

App::~App() = default;

bool App::OnInit() {
    wxImage::AddHandler(new wxPNGHandler());
    MemoryLeakDetector();
    _mainWindow = new MainWindow();
    _mainWindow->Initialize();
    _mainWindow->Show();
    return true;
}
