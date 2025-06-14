#pragma once
#include <deque>
#include <wx/string.h>

struct Operator
{
    unsigned int Precedence = 0;
    unsigned int AppliesTo = 0;
};

// TODO expand types and also make all buttons send this type around
// instead of wxString
struct Token
{
    wxString Value;
    enum class TYPE : uint8_t
    {
        UNKNOWN,
        NUMBER,
        OPERATOR,
    };
    TYPE Type = TYPE::UNKNOWN;
    Operator Operator;
};

class B2PMath
{
private:
    std::deque<Token> _holdingQueue;
    std::deque<Token> _outputQueue;
    std::unordered_map<wxString, Operator> _operatorMap;
    wxString Solve();

public:
    B2PMath();
    ~B2PMath() = default;

    B2PMath(const B2PMath&) = delete;
    B2PMath& operator=(const B2PMath&) = delete;
    B2PMath(B2PMath&&) = delete;
    B2PMath& operator=(B2PMath&&) = delete;

    wxString EvaluateExpression(const wxString& expression);
};
