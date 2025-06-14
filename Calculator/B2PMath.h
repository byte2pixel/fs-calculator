#pragma once
#include <deque>
#include <wx/string.h>

#include "EquationProvider.h"
#include "Utility.h"

class B2PMath
{
private:
    std::deque<Token> _holdingQueue;
    std::deque<Token> _outputQueue;
    wxString Solve();
    EquationProvider* _equationProvider;

public:
    B2PMath(EquationProvider* equationProvider);
    ~B2PMath() = default;

    B2PMath(const B2PMath&) = delete;
    B2PMath& operator=(const B2PMath&) = delete;
    B2PMath(B2PMath&&) = delete;
    B2PMath& operator=(B2PMath&&) = delete;

    wxString EvaluateExpression();
};
