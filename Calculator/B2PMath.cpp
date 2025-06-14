#include "B2PMath.h"
#include <wx/tokenzr.h>

B2PMath::B2PMath()
{
    _operatorMap = {
        {"+", {1, 2}},
        {"-", {1, 2}},
        {"*", {2, 2}},
        {"/", {2, 2}},
        {"%", {2, 2}},
        {"^", {3, 2}},
        {"sin", {4, 1}},
        {"cos", {4, 1}},
        {"tan", {4, 1}},
        {"log", {4, 1}}
    };
}

wxString B2PMath::EvaluateExpression(const wxString& expression)
{
    _outputQueue.clear();
    _holdingQueue.clear();

    wxStringTokenizer tokenizer(expression);

    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();

        double value;
        if (token.ToDouble(&value))
        {
            _outputQueue.push_back({token, Token::TYPE::NUMBER});
        }
        else if (_operatorMap.contains(token))
        {
            const Operator& newOp = _operatorMap[token];

            while (!_holdingQueue.empty())
            {
                Token& topOp = _holdingQueue.front();

                if (topOp.Operator.Precedence < newOp.Precedence)
                    break;

                _outputQueue.push_back(topOp);
                _holdingQueue.pop_front();
            }

            Token opToken;
            opToken.Value = token;
            opToken.Type = Token::TYPE::OPERATOR;
            opToken.Operator = newOp;
            _holdingQueue.push_front(opToken);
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

                if (Value == "sin") result = sin(number);
                else if (Value == "cos") result = cos(number);
                else if (Value == "tan") result = tan(number);
                else if (Value == "Negate") result = -number;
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
