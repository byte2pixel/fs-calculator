#include "MainWindow.h"
#include "ButtonFactory.h"
#include "CalcButtonBase.h"
#include "CalculatorDisplay.h"
#include "utility.h"

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
    EVT_MENU(MENU_OPTIONS_RADIANS, MainWindow::OnRadiansSelected)
    EVT_MENU(MENU_OPTIONS_DEGREES, MainWindow::OnDegreesSelected)
    EVT_MENU(MENU_OPTIONS_CLEAR, MainWindow::OnClearSelected)
    EVT_MENU(MENU_OPTIONS_DELETE, MainWindow::OnDeleteSelected)
    EVT_CHAR_HOOK(MainWindow::OnKeyDown)
wxEND_EVENT_TABLE();

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Mel's Calculator")
{
    _display = nullptr;
}

MainWindow::~MainWindow()
{
    if (_display)
    {
        delete _display;
        _display = nullptr;
    }
}

/**
 * @brief Initialize the main window and its components
 */
void MainWindow::Initialize()
{
    this->SetBackgroundColour(wxColour(18,18,18));
    // Create the menu bar and options menu
    wxMenuBar* menuBar = new wxMenuBar();
    wxMenu* optionsMenu = new wxMenu();
    wxMenuItem* degreesMenuItem = new wxMenuItem(
        optionsMenu, MENU_OPTIONS_DEGREES, "Degrees\tD", "Use degrees for trigonometric functions", wxITEM_RADIO);
    wxMenuItem* radianMenuItem = new wxMenuItem(
        optionsMenu, MENU_OPTIONS_RADIANS, "Radians\tR", "Use radians for trigonometric functions", wxITEM_RADIO);
    wxMenuItem* clearMenuItem = new wxMenuItem(
        optionsMenu, MENU_OPTIONS_CLEAR, "Clear\tEsc", "Clear the display", wxITEM_NORMAL);
    wxMenuItem* deleteMenuItem = new wxMenuItem(optionsMenu, MENU_OPTIONS_DELETE, "Delete\tBackspace", "Delete the last character", wxITEM_NORMAL);
    optionsMenu->Append(degreesMenuItem);
    optionsMenu->Append(radianMenuItem);
    optionsMenu->AppendSeparator();
    optionsMenu->Append(clearMenuItem);
    optionsMenu->Append(deleteMenuItem);
    menuBar->Append(optionsMenu, "Options");
    radianMenuItem->Check(true);
    SetMenuBar(menuBar);

    wxBoxSizer *topSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    _display = new CalculatorDisplay(this, DISPLAY_ID);
    topSizer->Add(_display, 1, wxEXPAND | wxALL, 0);
    topSizer->Add(bottomSizer, 6, wxEXPAND | wxALL, 0);
    wxBoxSizer *column1Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column2Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column3Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column4Sizer = new wxBoxSizer(wxVERTICAL);

    ButtonFactory::CreateColumn1Buttons(this, _display, column1Sizer);
    ButtonFactory::CreateColumn2Buttons(this, _display, column2Sizer);
    ButtonFactory::CreateColumn3Buttons(this, _display, column3Sizer);
    ButtonFactory::CreateColumn4Buttons(this, _display, column4Sizer);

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

// ReSharper disable once CppMemberFunctionMayBeConst
void MainWindow::OnRadiansSelected(wxCommandEvent& event)
{
    _display->OnRadiansSelected();
    CalculatorProcessor::SetIsRadians(true);
}
// ReSharper disable once CppMemberFunctionMayBeConst
void MainWindow::OnDegreesSelected(wxCommandEvent& event)
{
    _display->OnDegreesSelected();
    CalculatorProcessor::SetIsRadians(false);
}

// ReSharper disable once CppMemberFunctionMayBeConst
void MainWindow::OnClearSelected(wxCommandEvent& event)
{
    _display->ClearDisplay();
}

// ReSharper disable once CppMemberFunctionMayBeConst
void MainWindow::OnDeleteSelected(wxCommandEvent& event)
{
    _display->DeleteLastCharacter();
}

// ReSharper disable once CppMemberFunctionMayBeStatic
void MainWindow::OnKeyDown(wxKeyEvent& event)
{
    switch (event.GetKeyCode())
    {
        case WXK_NUMPAD9:
        case '9':
            ButtonFactory::FindButtonByName("number_9")->OnKeyboardKey();
            break;
        case WXK_NUMPAD8:
            ButtonFactory::FindButtonByName("number_8")->OnKeyboardKey();
            break;
        case '8':
            if (!event.ShiftDown())
                ButtonFactory::FindButtonByName("number_8")->OnKeyboardKey();
            else
                ButtonFactory::FindButtonByName("multiply")->OnKeyboardKey();
            break;
        case WXK_NUMPAD7:
        case '7':
            ButtonFactory::FindButtonByName("number_7")->OnKeyboardKey();
            break;
        case WXK_NUMPAD6:
        case '6':
            ButtonFactory::FindButtonByName("number_6")->OnKeyboardKey();
            break;
        case WXK_NUMPAD5:
            ButtonFactory::FindButtonByName("number_5")->OnKeyboardKey();
            break;
        case '5':
            if (!event.ShiftDown())
                ButtonFactory::FindButtonByName("number_5")->OnKeyboardKey();
            else
                ButtonFactory::FindButtonByName("modulo")->OnKeyboardKey();
            break;
        case WXK_NUMPAD4:
        case '4':
            ButtonFactory::FindButtonByName("number_4")->OnKeyboardKey();
            break;
        case WXK_NUMPAD3:
        case '3':
            ButtonFactory::FindButtonByName("number_3")->OnKeyboardKey();
            break;
        case WXK_NUMPAD2:
        case '2':
            ButtonFactory::FindButtonByName("number_2")->OnKeyboardKey();
            break;
        case WXK_NUMPAD1:
        case '1':
            ButtonFactory::FindButtonByName("number_1")->OnKeyboardKey();
            break;
        case WXK_NUMPAD0:
        case '0':
            ButtonFactory::FindButtonByName("number_0")->OnKeyboardKey();
            break;
        case WXK_NUMPAD_ADD:
        case WXK_ADD:
        case VK_OEM_PLUS:
            ButtonFactory::FindButtonByName("add")->OnKeyboardKey();
            break;
        case WXK_NUMPAD_SUBTRACT:
        case WXK_SUBTRACT:
        case VK_OEM_MINUS:
            ButtonFactory::FindButtonByName("subtract")->OnKeyboardKey();
            break;
        case '-':
            if (!event.ShiftDown())
                ButtonFactory::FindButtonByName("subtract")->OnKeyboardKey();
            break;
        case WXK_NUMPAD_DIVIDE:
            ButtonFactory::FindButtonByName("divide")->OnKeyboardKey();
            break;
        case '/':
            if (!event.ShiftDown())
                ButtonFactory::FindButtonByName("divide")->OnKeyboardKey();
            break;
        case WXK_NUMPAD_MULTIPLY:
            ButtonFactory::FindButtonByName("multiply")->OnKeyboardKey();
            break;
        case WXK_NUMPAD_DECIMAL:
        case VK_OEM_PERIOD:
        case '.':
            ButtonFactory::FindButtonByName("decimal")->OnKeyboardKey();
            break;
        case WXK_NUMPAD_ENTER:
        case WXK_NUMPAD_EQUAL:
        case WXK_RETURN:
            ButtonFactory::FindButtonByName("equal")->OnKeyboardKey();
            break;
        case '=':
            if (!event.ShiftDown())
                ButtonFactory::FindButtonByName("equal")->OnKeyboardKey();
            else
                ButtonFactory::FindButtonByName("add")->OnKeyboardKey();
            break;
        default:
            event.Skip(); // Let the event propagate if not handled
            break;
    }
}
