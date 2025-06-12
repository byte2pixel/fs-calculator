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
    wxBoxSizer *topSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    wxTextCtrl *display = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxSize(500, 100), wxTE_RIGHT | wxTE_READONLY);
    topSizer->Add(display, 1, wxEXPAND | wxALL, 2);
    topSizer->Add(bottomSizer, 5, wxEXPAND | wxALL, 2);
    wxBoxSizer *column1Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column2Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column3Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column4Sizer = new wxBoxSizer(wxVERTICAL);
    const wxFont buttonFont(36, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
    const wxSize buttonSize(100, 100);
    wxString col1Labels[6] = {
        "SIN", "%", "7", "4", "1", "+/-",
    };
    wxString col2Labels[6] = {
        "COS", "/", "8", "5", "2", "0",
    };
    wxString col3Labels[6] = {
        "TAN", "*", "9", "6", "3", ".",
    };
    for (const auto& label : col1Labels) {
        wxButton *button = new wxButton(this, wxID_ANY, label);
        button->SetMinSize(buttonSize);
        button->SetFont(buttonFont);
        column1Sizer->Add(button, 1, wxEXPAND | wxALL, 4);
    }
    for (const auto& label : col2Labels) {
        wxButton *button = new wxButton(this, wxID_ANY, label);
        button->SetMinSize(buttonSize);
        button->SetFont(buttonFont);
        column2Sizer->Add(button, 1, wxEXPAND | wxALL, 4);
    }
    for (const auto& label : col3Labels) {
        wxButton *button = new wxButton(this, wxID_ANY, label);
        button->SetMinSize(wxSize(100, 100));
        button->SetFont(buttonFont);
        column3Sizer->Add(button, 1, wxEXPAND | wxALL, 4);
    }
    for (int row = 0; row < 5; row++)
    {
        const wxString col4Labels[5] = {
            "C", "DEL", "-", "+", "=",
        };
        wxButton *button = new wxButton(this, wxID_ANY, col4Labels[row]);
        button->SetMinSize(wxSize(100, 100));
        button->SetFont(buttonFont);
        if (row < 4)
            column4Sizer->Add(button, 1, wxEXPAND | wxALL, 4);
        else
            column4Sizer->Add(button, 2, wxEXPAND | wxALL, 4);
    }
    bottomSizer->Add(column1Sizer, 1, wxEXPAND | wxALL, 2);
    bottomSizer->Add(column2Sizer, 1, wxEXPAND | wxALL, 2);
    bottomSizer->Add(column3Sizer, 1, wxEXPAND | wxALL, 2);
    bottomSizer->Add(column4Sizer, 1, wxEXPAND | wxALL, 2);

    topSizer->SetSizeHints(this);
    this->SetIcon(wxICON(IDI_ICON1));
    this->SetSizer(topSizer);
    this->Layout(); // <-- virtual function, can be bad to call in the constructor
}

// Event handlers
// TODO: Add event handler(s) for the buttons.
