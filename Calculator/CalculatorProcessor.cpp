#include "CalculatorProcessor.h"
#include <wx/tokenzr.h>

CalculatorProcessor* CalculatorProcessor::_instance = nullptr;
std::mutex CalculatorProcessor::_instanceMutex;

CalculatorProcessor* CalculatorProcessor::GetInstance()
{
    std::lock_guard lock(_instanceMutex);
    if (_instance == nullptr)
    {
        _instance = new CalculatorProcessor();
    }
    return _instance;
}

CalculatorProcessor::CalculatorProcessor()
{
    _instance = nullptr;
    _operatorMap = {
        {"+", {1, 2}},
        {"-", {1, 2}},
        {"*", {2, 2}},
        {"/", {2, 2}},
        {"%", {2, 2}},
        {"SIN", {4, 1}},
        {"COS", {4, 1}},
        {"TAN", {4, 1}},
        {"+/-", {0, 1}}, // Special case for negation
    };
}

CalculatorProcessor::~CalculatorProcessor()
{
    _outputQueue.clear();
    _holdingQueue.clear();
    _equation.clear();
    _operatorMap.clear();
    if (_instance)
    {
        delete _instance;
        _instance = nullptr;
    }
}

// TODO - this is a bit messy, refactor to make it cleaner.
// TODO - Fix bug with using decimal with no leading digit.
wxString CalculatorProcessor::AddToEquation(const ButtonData& data)
{
    std::deque<Token> tokens = GetTokens();
    Token lastToken = tokens.back();
    tokens.pop_back(); // remove the last token for now...

    if (data.Type == BUTTON_TYPE::NEGATE)
    {
        if (lastToken.IsNumber() || lastToken.IsUnknown())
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
        else if (lastToken.IsOperator())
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
    else if (data.Type == BUTTON_TYPE::BINARY_OPERATOR)
    {
        if (lastToken.IsBinary())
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
    else if (data.Type == BUTTON_TYPE::UNARY_OPERATOR)
    {
        if (lastToken.IsNumber())
        {
            // solve the last number with the unary operator
            // put this toke and the number into the queue and solve
            Token solvedUnary = SolveUnary(lastToken, data.Value);
            tokens.push_back(solvedUnary);
        }
        else
        {
            // skip the operator and apply to the token before it
            if (tokens.empty())
            {
                return _equation; // nothing to apply to
            }
            Token previousToken = tokens.back();
            tokens.pop_back();
            Token solvedUnary = SolveUnary(previousToken, data.Value);
            tokens.push_back(previousToken);
            tokens.push_back(lastToken);
            tokens.push_back(solvedUnary);
        }
    }
    else if (data.Type == BUTTON_TYPE::EQUAL)
    {
        // If the last token is an operator, remove it
        if (lastToken.IsOperator())
        {
            tokens.pop_back();
        }
    }
    else if (data.Type == BUTTON_TYPE::NUMBER || data.Type == BUTTON_TYPE::DECIMAL)
    {
        // If the last token is a number, append to it
        if (lastToken.IsNumber())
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
            Token newToken;
            newToken.Type = Token::TYPE::NUMBER;
            if (data.Type == BUTTON_TYPE::DECIMAL)
            {
                newToken.Value = "0" + data.Value; // Start with 0 if it's a decimal
            }
            else
            {
                newToken.Value = data.Value; // Just the number
            }
            tokens.push_back(lastToken);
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

void CalculatorProcessor::ClearEquation()
{
    _equation.clear();
    _equation.Append("0");
}

void CalculatorProcessor::SetEquation(const wxString& equation)
{
    _equation = equation;
}

wxString CalculatorProcessor::DeleteLastCharacter()
{
    if (!_equation.IsEmpty())
    {
        _equation.RemoveLast();
        if (_equation.IsEmpty())
        {
            _equation.Append("0");
        }
        else if (_equation.Last() == ' ')
        {
            _equation.RemoveLast(); // Remove the space before the operator
        }
    }
    return _equation;
}

std::deque<Token> CalculatorProcessor::GetTokens()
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

wxString CalculatorProcessor::EvaluateExpression()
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

wxString CalculatorProcessor::Solve()
{
    std::deque<double> solutionStack;

    for (const auto& output : _outputQueue)
    {
        if (output.IsNumber())
        {
            double value;
            if (output.Value.ToDouble(&value))
            {
                solutionStack.push_front(value);
            }
            else
            {
                return "Error";
            }
        }
        else if (output.IsOperator())
        {
            if (solutionStack.size() < output.Operator.AppliesTo)
            {
                return "Error";
            }

            if (output.IsBinary())
            {

                const double second = solutionStack.front(); solutionStack.pop_front();
                const double first = solutionStack.front(); solutionStack.pop_front();
                double result = 0;

                if (output.Value == "+") result = first + second;
                else if (output.Value == "-") result = first - second;
                else if (output.Value == "*") result = first * second;
                else if (output.Value == "/") {
                    if (second == 0) return "Error";  // NOLINT(clang-diagnostic-float-equal)
                    result = first / second;
                }
                else if (output.Value == "%") {
                    if (second == 0) return "Error"; // NOLINT(clang-diagnostic-float-equal)
                    result = fmod(first, second);
                }
                else return "Error: Invalid operator";

                solutionStack.push_front(result);
            }
            else if (output.IsUnary())
            {
                const double number = solutionStack.front(); solutionStack.pop_front();
                double result = 0;

                if (output.Value == "SIN") result = sin(number);
                else if (output.Value == "COS") result = cos(number);
                else if (output.Value == "TAN") result = tan(number);
                else if (output.Value == "+/-") result = -number;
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

Token CalculatorProcessor::SolveUnary(const Token& operand, const wxString& operatorValue)
{
    Token operatorToken;
    operatorToken.Type = Token::TYPE::OPERATOR;
    operatorToken.Value = operatorValue;
    operatorToken.Operator = _operatorMap[operatorValue];

    _outputQueue.clear();
    _holdingQueue.clear();

    _outputQueue.push_back(operand);
    _outputQueue.push_back(operatorToken);

    wxString result = Solve();

    Token resultToken;
    resultToken.Type = Token::TYPE::NUMBER;
    resultToken.Value = result;

    return resultToken;
}
