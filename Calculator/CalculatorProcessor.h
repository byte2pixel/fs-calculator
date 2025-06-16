#pragma once
#include <deque>
#include <map>
#include <wx/string.h>
#include "Utility.h"
#include "mutex"
#include "memory"


class CalculatorProcessor
{
private:
    static CalculatorProcessor* _instance;
    static std::mutex _instanceMutex;

protected:
    CalculatorProcessor();
    ~CalculatorProcessor();

    std::deque<Token> _holdingQueue;
    std::deque<Token> _outputQueue;
    wxString _equation = "";
    std::map<wxString, Operator> _operatorMap;
    wxString Solve();
    Token SolveUnary(const Token& operand, const wxString& operatorValue);
    [[nodiscard]] std::deque<Token> GetTokens();

public:
    CalculatorProcessor(const CalculatorProcessor&) = delete;
    CalculatorProcessor& operator=(const CalculatorProcessor&) = delete;
    CalculatorProcessor(CalculatorProcessor&&) = delete;
    CalculatorProcessor& operator=(CalculatorProcessor&&) = delete;

    static CalculatorProcessor *GetInstance();

    void AddToEquation(const ButtonData& data);
    [[nodiscard]] wxString DeleteLastCharacter();
    void ClearEquation();
    void SetEquation(const wxString& equation);
    [[nodiscard]] wxString GetEquation() const;
    wxString EvaluateExpression();
};
