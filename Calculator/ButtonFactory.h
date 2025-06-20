#pragma once
#include <wx/wx.h>
#include "CalcButtonBase.h"

struct ButtonLayoutData
{
    wxString Name;
    int Proportion = 1;
    int Flag = wxEXPAND | wxALL;
    int Border = 2;
};

class ButtonFactory
{
private:
    static std::map<wxString, CalcButtonBase*> _buttons;
public:
    static void ApplyLayout(wxFrame* frame, CalculatorDisplay *display, wxBoxSizer* sizer, const std::vector<ButtonLayoutData>& layoutData);
    static void CreateColumn1Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn2Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn3Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static void CreateColumn4Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);
    static CalcButtonBase* CreateButtonByName(wxFrame* frame, const wxString& name, CalculatorDisplay* display);
    static CalcButtonBase* CreateButton(wxFrame* frame, const ButtonData& buttonData, CalculatorDisplay* display);
    static CalcButtonBase* FindButtonByName(const wxString& name);
};
