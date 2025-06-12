#include "MainWindow.h"
#include "utility.h"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
  // TODO: register events here...
wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Mel's SWE Calculator", wxPoint(0, 0), wxSize(500, 800))
{
}

MainWindow::~MainWindow() = default;

/**
 * @brief Initialize the main window and its components
 */
void MainWindow::Initialize()
{
	this->SetIcon(wxICON(IDI_ICON1)); // Set the icon for the main window
    this->Layout(); // <-- virtual function, can be bad to call in the constructor
}


// Event handlers
// TODO: Add event handler(s) for the buttons.
