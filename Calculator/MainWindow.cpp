#include "MainWindow.h"
#include "CalcButtonBase.h"
#include "CalculatorDisplay.h"
#include "ClearButton.h"
#include "DeleteButton.h"
#include "EqualButton.h"
#include "NegateButton.h"
#include "utility.h"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
  // TODO: register events here...
wxEND_EVENT_TABLE()

static const ButtonLayout Col1Buttons[] = {
    { "SIN", KEYPAD_SIN_ID, CALCULATOR_BUTTON_TYPE::UNARY_OPERATOR },
    { "%", KEYPAD_MODULO_ID, CALCULATOR_BUTTON_TYPE::BINARY_OPERATOR },
    { "7", KEYPAD_7_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { "4", KEYPAD_4_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { "1", KEYPAD_1_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { "+/-", KEYPAD_NEGATIVE_ID, CALCULATOR_BUTTON_TYPE::NEGATIVE },
};
static const ButtonLayout Col2Buttons[] = {
    { "COS", KEYPAD_COS_ID, CALCULATOR_BUTTON_TYPE::UNARY_OPERATOR },
    { "/", KEYPAD_DIVIDE_ID, CALCULATOR_BUTTON_TYPE::BINARY_OPERATOR },
    { "8", KEYPAD_8_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { "5", KEYPAD_5_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { "2", KEYPAD_2_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { "0", KEYPAD_0_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
};
static const ButtonLayout Col3Buttons[] = {
    { "TAN", KEYPAD_TAN_ID, CALCULATOR_BUTTON_TYPE::UNARY_OPERATOR },
    { "*", KEYPAD_MULTIPLY_ID, CALCULATOR_BUTTON_TYPE::BINARY_OPERATOR },
    { "9", KEYPAD_9_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { "6", KEYPAD_6_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { "3", KEYPAD_3_ID, CALCULATOR_BUTTON_TYPE::NUMBER },
    { ".", KEYPAD_DECIMAL_ID, CALCULATOR_BUTTON_TYPE::DECIMAL },
};
static const ButtonLayout Col4Buttons[] = {
    { "C", KEYPAD_CLEAR_ID, CALCULATOR_BUTTON_TYPE::CLEAR},
    { "DEL", KEYPAD_BACKSPACE_ID, CALCULATOR_BUTTON_TYPE::BACKSPACE },
    { "-", KEYPAD_SUBTRACT_ID, CALCULATOR_BUTTON_TYPE::BINARY_OPERATOR },
    { "+", KEYPAD_ADD_ID, CALCULATOR_BUTTON_TYPE::BINARY_OPERATOR },
    { "=", KEYPAD_EQUAL_ID, CALCULATOR_BUTTON_TYPE::EQUAL }
};

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Mel's Calculator")
{
}

MainWindow::~MainWindow() = default;

/**
 * @brief Initialize the main window and its components
 */
void MainWindow::Initialize()
{
    this->SetBackgroundColour(*wxBLACK);
    wxBoxSizer *topSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    CalculatorDisplay *display = new CalculatorDisplay(this, DISPLAY_ID, "2+2");
    topSizer->Add(display, 0, wxEXPAND | wxALL, 2);
    topSizer->Add(bottomSizer, 1, wxEXPAND | wxALL, 2);
    wxBoxSizer *column1Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column2Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column3Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column4Sizer = new wxBoxSizer(wxVERTICAL);

    for (const auto& buttonLayout : Col1Buttons)
    {
        if (buttonLayout.Type == CALCULATOR_BUTTON_TYPE::NEGATIVE)
        {
            column1Sizer->Add(new NegateButton(this, display), 1, wxEXPAND | wxALL, 2);
            continue;
        }
        column1Sizer->Add(new CalcButtonBase(this, buttonLayout, display), 1, wxEXPAND | wxALL, 2);
    }
    for (const auto& buttonLayout : Col2Buttons)
    {
        column2Sizer->Add(new CalcButtonBase(this, buttonLayout, display), 1, wxEXPAND | wxALL, 2);
    }
    for (const auto& buttonLayout : Col3Buttons)
    {
        column3Sizer->Add(new CalcButtonBase(this, buttonLayout, display), 1, wxEXPAND | wxALL, 2);
    }
    for (const auto& buttonLayout : Col4Buttons)
    {
        // TODO: need to pull all this code into a button factory that will create the buttons based on the type
        const int portion = buttonLayout.Type == CALCULATOR_BUTTON_TYPE::EQUAL ? 2 : 1;
        if (buttonLayout.Type == CALCULATOR_BUTTON_TYPE::BACKSPACE)
        {
            column4Sizer->Add(new DeleteButton(this, display), portion, wxEXPAND | wxALL, 2);
            continue;
        }
        if (buttonLayout.Type == CALCULATOR_BUTTON_TYPE::CLEAR)
        {
            column4Sizer->Add(new ClearButton(this, display), portion, wxEXPAND | wxALL, 2);
            continue;
        }
        if (buttonLayout.Type == CALCULATOR_BUTTON_TYPE::EQUAL)
        {
            column4Sizer->Add(new EqualButton(this, display), portion, wxEXPAND | wxALL, 2);
            continue;
        }
        column4Sizer->Add(new CalcButtonBase(this, buttonLayout, display), portion, wxEXPAND | wxALL, 2);
    }

    bottomSizer->Add(column1Sizer, 1, wxEXPAND | wxALL, 0);
    bottomSizer->Add(column2Sizer, 1, wxEXPAND | wxALL, 0);
    bottomSizer->Add(column3Sizer, 1, wxEXPAND | wxALL, 0);
    bottomSizer->Add(column4Sizer, 1, wxEXPAND | wxALL, 0);

    this->SetMinClientSize(wxSize(850, 800));
    topSizer->SetSizeHints(this);
    this->SetIcon(wxICON(IDI_ICON1));
    this->SetSizer(topSizer);
    this->Layout(); // <-- virtual function, can be bad to call in the constructor
}

// Event handlers
// TODO: Add event handler(s) for the buttons.
