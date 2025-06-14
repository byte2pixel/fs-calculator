#pragma once
#include <deque>
#include <map>
#include <wx/string.h>
#include "Utility.h"


class EquationProvider
{
private:
    std::deque<Token> _holdingQueue;
    std::deque<Token> _outputQueue;
    wxString _equation = "";
    std::map<wxString, Operator> _operatorMap;
    wxString Solve();
    Token SolveUnary(const Token& operand, const wxString& operatorValue);
    [[nodiscard]] std::deque<Token> GetTokens();

public:
    EquationProvider();
    ~EquationProvider();
    EquationProvider(const EquationProvider&) = delete;
    EquationProvider& operator=(const EquationProvider&) = delete;
    EquationProvider(EquationProvider&&) = delete;
    EquationProvider& operator=(EquationProvider&&) = delete;

    [[nodiscard]] wxString AddToEquation(const ButtonData& data);
    [[nodiscard]] wxString DeleteLastCharacter();
    void ClearEquation();
    void SetEquation(const wxString& equation);
    wxString EvaluateExpression();
};
