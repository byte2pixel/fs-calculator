#pragma once
#include <wx/wx.h>
#include "CalcButtonBase.h"

class ButtonFactory
{
public:
    static void CreateColumn1Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn2Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn3Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn4Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static wxPanel* CreateButton(wxFrame* frame, const ButtonData& buttonData, CalculatorDisplay* display);
    static wxPanel* CreateAddButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateSubtractButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateMultiplyButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateDivideButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateClearButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateDeleteButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateNegateButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateCosButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateSinButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateTanButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateEqualButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateDecimalButton(wxFrame* frame, CalculatorDisplay* display);
    static wxPanel* CreateNumberButton(wxFrame* frame, int id, const wxString& value, const wxString& label, BUTTON_TYPE type, CalculatorDisplay* display);
};
