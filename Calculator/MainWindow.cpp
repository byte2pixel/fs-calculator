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
    EquationProvider* equationProvider = new EquationProvider();
    CalculatorDisplay *display = new CalculatorDisplay(this, DISPLAY_ID, equationProvider);
    topSizer->Add(display, 0, wxEXPAND | wxALL, 2);
    topSizer->Add(bottomSizer, 1, wxEXPAND | wxALL, 2);
    wxBoxSizer *column1Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column2Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column3Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column4Sizer = new wxBoxSizer(wxVERTICAL);

    column1Sizer->Add(new CalcButtonBase(this, { KEYPAD_SIN_ID, "SIN", "SIN", BUTTON_TYPE::UNARY_OPERATOR }, display), 1, wxEXPAND | wxALL, 2);
    column1Sizer->Add(new CalcButtonBase(this, { KEYPAD_MODULO_ID, "%", "%", BUTTON_TYPE::BINARY_OPERATOR }, display), 1, wxEXPAND | wxALL, 2);
    column1Sizer->Add(new CalcButtonBase(this, { KEYPAD_7_ID, "7", "7", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column1Sizer->Add(new CalcButtonBase(this, { KEYPAD_4_ID, "4", "4", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column1Sizer->Add(new CalcButtonBase(this, { KEYPAD_1_ID, "1", "1", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column1Sizer->Add(new NegateButton(this, display), 1, wxEXPAND | wxALL, 2);

    column2Sizer->Add(new CalcButtonBase(this, { KEYPAD_COS_ID, "COS", "COS", BUTTON_TYPE::UNARY_OPERATOR }, display), 1, wxEXPAND | wxALL, 2);
    column2Sizer->Add(new CalcButtonBase(this, { KEYPAD_DIVIDE_ID, "/", "/", BUTTON_TYPE::BINARY_OPERATOR }, display), 1, wxEXPAND | wxALL, 2);
    column2Sizer->Add(new CalcButtonBase(this, { KEYPAD_8_ID, "8", "8", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column2Sizer->Add(new CalcButtonBase(this, { KEYPAD_5_ID, "5", "5", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column2Sizer->Add(new CalcButtonBase(this, { KEYPAD_2_ID, "2", "2", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column2Sizer->Add(new CalcButtonBase(this, { KEYPAD_0_ID, "0", "0", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);

    column3Sizer->Add(new CalcButtonBase(this, { KEYPAD_TAN_ID, "TAN", "TAN", BUTTON_TYPE::UNARY_OPERATOR }, display), 1, wxEXPAND | wxALL, 2);
    column3Sizer->Add(new CalcButtonBase(this, { KEYPAD_MULTIPLY_ID, "*", "*", BUTTON_TYPE::BINARY_OPERATOR }, display), 1, wxEXPAND | wxALL, 2);
    column3Sizer->Add(new CalcButtonBase(this, { KEYPAD_9_ID, "9", "9", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column3Sizer->Add(new CalcButtonBase(this, { KEYPAD_6_ID, "6", "6", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column3Sizer->Add(new CalcButtonBase(this, { KEYPAD_3_ID, "3", "3", BUTTON_TYPE::NUMBER }, display), 1, wxEXPAND | wxALL, 2);
    column3Sizer->Add(new CalcButtonBase(this, { KEYPAD_DECIMAL_ID, ".", ".", BUTTON_TYPE::DECIMAL }, display), 1, wxEXPAND | wxALL, 2);

    column4Sizer->Add(new ClearButton(this, display), 1, wxEXPAND | wxALL, 2);
    column4Sizer->Add(new DeleteButton(this, display), 1, wxEXPAND | wxALL, 2);
    column4Sizer->Add(new CalcButtonBase(this, { KEYPAD_SUBTRACT_ID, "-", "-", BUTTON_TYPE::BINARY_OPERATOR }, display), 1, wxEXPAND | wxALL, 2);
    column4Sizer->Add(new CalcButtonBase(this, { KEYPAD_ADD_ID, "+", "+", BUTTON_TYPE::BINARY_OPERATOR }, display), 1, wxEXPAND | wxALL, 2);
    column4Sizer->Add(new EqualButton(this, display, equationProvider), 2, wxEXPAND | wxALL, 2);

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
