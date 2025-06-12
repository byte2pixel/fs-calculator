#include "MainWindow.h"
#include "utility.h"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
  // TODO: register events here...
wxEND_EVENT_TABLE()

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Mel's Calculator", wxPoint(0, 0), wxSize(500, 800))
{
}

MainWindow::~MainWindow() = default;

/**
 * @brief Initialize the main window and its components
 */
void MainWindow::Initialize()
{
    wxBoxSizer *topSizer = new wxBoxSizer( wxVERTICAL );
    wxTextCtrl *display = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxSize(500, 100), wxTE_RIGHT | wxTE_READONLY);
    topSizer->Add(display, 1, wxEXPAND | wxALL, 5);
    wxGridSizer *gridSizer = new wxGridSizer(6, 4, 5, 5);
    wxString buttonLabels[24] = {
        "SIN", "COS", "TAN", "C",
        "%", "/", "*","DEL",
        "7", "8", "9", "-",
        "4", "5", "6", "+",
        "1", "2", "3", "=",
        "+/-", "0", ".", "="
    };
    for (const auto& label : buttonLabels) {
        wxButton *button = new wxButton(this, wxID_ANY, label);
        button->SetMinSize(wxSize(100, 100));
        button->SetFont(wxFont(36, wxFONTFAMILY_TELETYPE, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        gridSizer->Add(button, 1, wxEXPAND | wxALL, 5);
    }
    topSizer->Add(gridSizer, 5, wxEXPAND | wxALL, 5);
    topSizer->SetSizeHints(this);
	this->SetIcon(wxICON(IDI_ICON1));
    this->SetSizer(topSizer);
    this->Layout(); // <-- virtual function, can be bad to call in the constructor
}


// Event handlers
// TODO: Add event handler(s) for the buttons.
