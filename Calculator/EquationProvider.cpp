#include "EquationProvider.h"

#include <wx/tokenzr.h>

wxString EquationProvider::AddToEquation(const ButtonData& data)
{
    std::deque<Token> tokens = GetTokens();
    Token lastToken = tokens.back();
    tokens.pop_back(); // remove the last token for now...

    if (data.Type == BUTTON_TYPE::NEGATE)
    {
        if (lastToken.Type == Token::TYPE::NUMBER || lastToken.Type == Token::TYPE::UNKNOWN)
        {
            Token newToken;
            newToken.Type = Token::TYPE::NUMBER;
            newToken.Value = lastToken.Value;
            if (lastToken.Value.StartsWith("-"))
            {
                newToken.Value = lastToken.Value.SubString(1, lastToken.Value.Length() - 1);
            }
            else if (lastToken.Value != "0")
            {
                newToken.Value = "-" + lastToken.Value;
            }
            tokens.push_back(newToken);
        }
        else if (lastToken.Type == Token::TYPE::OPERATOR)
        {
            // negate the previous number and add it to the equation
            Token previousNumber = tokens.back();
            tokens.pop_back();
            Token newToken;
            newToken.Type = Token::TYPE::NUMBER;
            newToken.Value = "-" + previousNumber.Value;
            tokens.push_back(newToken);
        }
        else
        {
            // TODO not sure....
        }
    }
    else if (data.Type == BUTTON_TYPE::BINARY_OPERATOR
        || data.Type == BUTTON_TYPE::UNARY_OPERATOR)
    {
        if (lastToken.Type == Token::TYPE::OPERATOR)
        {
            // replace the last operator with the new one
            Token newToken;
            newToken.Type = Token::TYPE::OPERATOR;
            newToken.Value = data.Value;
            newToken.Operator = _operatorMap[data.Value];
            tokens.push_back(newToken);
        }
        else
        {
            tokens.push_back(lastToken);
            Token newToken;
            newToken.Type = Token::TYPE::OPERATOR;
            newToken.Value = data.Value;
            newToken.Operator = _operatorMap[data.Value];
            tokens.push_back(newToken);
        }
    }
    else if (data.Type == BUTTON_TYPE::NUMBER || data.Type == BUTTON_TYPE::DECIMAL)
    {
        // If the last token is a number, append to it
        if (lastToken.Type == Token::TYPE::NUMBER)
        {
            if (lastToken.Value != "0")
            {
                lastToken.Value.append(data.Value);
                tokens.push_back(lastToken);
            }
            else
            {
                Token newToken;
                newToken.Type = Token::TYPE::NUMBER;
                newToken.Value = data.Value;
                tokens.push_back(newToken);
            }
        }
        else
        {
            tokens.push_back(lastToken);
            Token newToken;
            newToken.Type = Token::TYPE::NUMBER;
            newToken.Value = data.Value;
            tokens.push_back(newToken);
        }
    }

    _equation.clear();
    while (!tokens.empty())
    {
        Token token = tokens.front();
        tokens.pop_front();
        _equation.append(token.Value);
        if (!tokens.empty())
        {
            _equation.append(" ");
        }
    }
    return _equation;
}

void EquationProvider::ClearEquation()
{
    _equation.clear();
    _equation.Append("0");
}

void EquationProvider::SetEquation(const wxString& equation)
{
    _equation = equation;
}

wxString EquationProvider::DeleteLastCharacter()
{
    if (!_equation.IsEmpty())
    {
        _equation.RemoveLast();
        if (_equation.Last() == ' ')
        {
            _equation.RemoveLast(); // Remove the space before the operator
        }
    }
    return _equation;
}

std::deque<Token> EquationProvider::GetTokens()
{
    wxStringTokenizer tokenizer(_equation);
    std::deque<Token> tokens;
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();
        double value;
        Token newToken;
        if (token.ToDouble(&value))
        {
            newToken.Type = Token::TYPE::NUMBER;
            newToken.Value = token;
        }
        else if (_operatorMap.contains(token))
        {
            const Operator& newOperator = _operatorMap[token];
            newToken.Type = Token::TYPE::OPERATOR;
            newToken.Value = token;
            newToken.Operator = newOperator;
        }
        else
        {
            newToken.Type = Token::TYPE::UNKNOWN;
            newToken.Value = token; // Keep the unknown token as is
        }
        tokens.push_back(newToken);
    }
    return tokens;
}
wxString EquationProvider::EvaluateExpression()
{
    _outputQueue.clear();
    _holdingQueue.clear();

    std::deque<Token> tokenStack = GetTokens();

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

wxString EquationProvider::Solve()
{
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
                else return "Error: Invalid operator";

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
