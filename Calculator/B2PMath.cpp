#include "B2PMath.h"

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
    for (const char c : expression)
    {
        if (std::isdigit(c))
        {
            _outputQueue.push_back({wxString(c), Token::TYPE::NUMBER, Operator()});
        }
        else if (_operatorMap.contains(c))
        {
            const Operator& newOp = _operatorMap[c];
            while (!_holdingQueue.empty())
            {
                if (_holdingQueue.front().Type == Token::TYPE::OPERATOR)
                {
                    const Operator& op = _holdingQueue.front().Operator;
                    if (op.Precedence >= newOp.Precedence)
                    {
                        _outputQueue.push_back(_holdingQueue.front());
                        _holdingQueue.pop_front();
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    return "Error"; // Invalid token in holding queue
                }
            }
            _holdingQueue.push_front({wxString(c), Token::TYPE::OPERATOR, newOp});
        }
        else
        {
            return "Error";
        }
    }
    while (!_holdingQueue.empty())
    {
        _outputQueue.push_back(_holdingQueue.front());
        _holdingQueue.pop_front();
    }
    if (_outputQueue.empty())
    {
        return "Error"; // No tokens to evaluate
    }
    return Solve();
}

wxString B2PMath::Solve()
{
    // TODO error handling
    std::deque<double> solutionStack;
    for (const auto& token : _outputQueue)
    {
        if (token.Type == Token::TYPE::NUMBER)
        {
            double value;
            token.Value.ToDouble(&value);
            solutionStack.push_front(value);
        }
        else if (token.Type == Token::TYPE::OPERATOR)
        {
            if (solutionStack.size() < token.Operator.AppliesTo)
            {
                return "Error"; // Not enough operands for the operator
            }
            wxString op = token.Value;
            const double arg1 = solutionStack[0];
            solutionStack.pop_front();
            const double arg2 = solutionStack[0];
            solutionStack.pop_front();

            double solutionResult = 0.0;
            if (op == "+")
            {
                solutionResult = arg1 + arg2;
            }
            else if (op == "-")
            {
                solutionResult = arg1 - arg2;
            }
            else if (op == "*")
            {
                solutionResult = arg1 * arg2;
            }
            else if (op == "/")
            {
                if (arg2 == 0.0) return "Error"; // Division by zero
                solutionResult = arg1 / arg2;
            }
            else if (op == "%")
            {
                if (arg2 == 0.0) return "Error"; // Division by zero
                solutionResult = static_cast<int>(arg1) % static_cast<int>(arg2);
            }
            else if (op == "^")
            {
                solutionResult = pow(arg1, arg2);
            }
            else if (op == "sin" || op == "cos" || op == "tan" || op == "log")
            {
                // TODO: Handle unary operators
                return "Error"; // Unary operators not implemented yet
            }
            else
            {
                return "Error"; // Unknown operator
            }
            solutionStack.push_front(solutionResult);
        }
    }
    if (solutionStack.size() != 1)
    {
        return "Error"; // Invalid expression
    }
    const double finalResult = solutionStack.front();
    wxString result;
    if (finalResult == static_cast<int>(finalResult)) // NOLINT(clang-diagnostic-float-equal)
    {
        result = wxString::Format("%d", static_cast<int>(finalResult));
    }
    else
    {
        result = wxString::Format("%f", finalResult);
    }
    _outputQueue.clear();
    _holdingQueue.clear();
    return result;
}
