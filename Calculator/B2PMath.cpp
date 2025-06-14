#include "B2PMath.h"
#include <wx/tokenzr.h>

// TODO remove this class and just put this into EquationProvider
B2PMath::B2PMath(EquationProvider* equationProvider)
{
    _equationProvider = equationProvider;
}

wxString B2PMath::EvaluateExpression()
{
    _outputQueue.clear();
    _holdingQueue.clear();

    std::deque<Token> tokenStack = _equationProvider->GetTokens();

    while (!tokenStack.empty())
    {
        Token token = tokenStack.front();
        tokenStack.pop_front();

        if (token.Type == Token::TYPE::NUMBER)
        {
            _outputQueue.push_back(token);
        }
        else if (token.Type == Token::TYPE::OPERATOR)
        {
            while (!_holdingQueue.empty())
            {
                Token& topOp = _holdingQueue.front();

                if (topOp.Operator.Precedence < token.Operator.Precedence)
                    break;

                _outputQueue.push_back(topOp);
                _holdingQueue.pop_front();
            }
            _holdingQueue.push_front(token);
        }
        else
        {
            return "Error: Invalid token";
        }
    }

    while (!_holdingQueue.empty())
    {
        _outputQueue.push_back(_holdingQueue.front());
        _holdingQueue.pop_front();
    }

    if (_outputQueue.empty())
    {
        return "Error";
    }
    return Solve();
}

wxString B2PMath::Solve()
{
    // TODO error handling
    std::deque<double> solutionStack;

    for (const auto& [Value, Type, Operator] : _outputQueue)
    {
        if (Type == Token::TYPE::NUMBER)
        {
            double value;
            if (Value.ToDouble(&value))
            {
                solutionStack.push_front(value);
            }
            else
            {
                return "Error";
            }
        }
        else if (Type == Token::TYPE::OPERATOR)
        {
            if (solutionStack.size() < Operator.AppliesTo)
            {
                return "Error";
            }

            if (Operator.AppliesTo == 2)
            {
                const double second = solutionStack.front(); solutionStack.pop_front();
                const double first = solutionStack.front(); solutionStack.pop_front();
                double result = 0;

                if (Value == "+") result = first + second;
                else if (Value == "-") result = first - second;
                else if (Value == "*") result = first * second;
                else if (Value == "/") {
                    if (second == 0) return "Error";  // NOLINT(clang-diagnostic-float-equal)
                    result = first / second;
                }
                else if (Value == "%") {
                    if (second == 0) return "Error"; // NOLINT(clang-diagnostic-float-equal)
                    result = fmod(first, second);
                }
                else return "Error: Unknown operator";

                solutionStack.push_front(result);
            }

            else if (Operator.AppliesTo == 1)
            {
                const double number = solutionStack.front(); solutionStack.pop_front();
                double result = 0;

                if (Value == "SIN") result = sin(number);
                else if (Value == "COS") result = cos(number);
                else if (Value == "TAN") result = tan(number);
                else if (Value == "+/-") result = -number;
                else return "Error";

                solutionStack.push_front(result);
            }
        }
    }

    if (solutionStack.size() != 1)
    {
        return "Error";
    }

    const double finalResult = solutionStack.front();
    wxString result;

    if (finalResult == static_cast<int>(finalResult))  // NOLINT(clang-diagnostic-float-equal)
    {
        result = wxString::Format("%d", static_cast<int>(finalResult));
    }
    else
    {
        result = wxString::Format("%.6g", finalResult);
    }

    _outputQueue.clear();
    _holdingQueue.clear();

    return result;
}
