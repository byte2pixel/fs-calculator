#pragma once
#include <wx/wx.h>
#include "CalcButtonBase.h"

class ButtonFactory
{
public:
    static void CreateColumn1Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn2Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn3Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn4Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer, CalculatorProcessor* equationProvider);
    static wxButton* CreateButton(wxFrame* frame, const ButtonData& buttonData, CalculatorDisplay* display);
    static wxButton* CreateAddButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateSubtractButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateMultiplyButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateDivideButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateClearButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateDeleteButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateNegateButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateCosButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateSinButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateTanButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateEqualButton(wxFrame* frame, CalculatorDisplay* display, CalculatorProcessor* equationProvider);
    static wxButton* CreateDecimalButton(wxFrame* frame, CalculatorDisplay* display);
    static wxButton* CreateNumberButton(wxFrame* frame, int id, const wxString& value, const wxString& label, BUTTON_TYPE type, CalculatorDisplay* display);
};
