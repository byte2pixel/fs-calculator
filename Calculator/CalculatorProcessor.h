#pragma once
#include <deque>
#include <map>
#include <wx/string.h>
#include "Utility.h"


class CalculatorProcessor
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
    CalculatorProcessor();
    ~CalculatorProcessor();
    CalculatorProcessor(const CalculatorProcessor&) = delete;
    CalculatorProcessor& operator=(const CalculatorProcessor&) = delete;
    CalculatorProcessor(CalculatorProcessor&&) = delete;
    CalculatorProcessor& operator=(CalculatorProcessor&&) = delete;

    [[nodiscard]] wxString AddToEquation(const ButtonData& data);
    [[nodiscard]] wxString DeleteLastCharacter();
    void ClearEquation();
    void SetEquation(const wxString& equation);
    wxString EvaluateExpression();
};
