#include "CalculatorProcessor.h"
#include <wx/tokenzr.h>

CalculatorProcessor* CalculatorProcessor::_instance = nullptr;
std::mutex CalculatorProcessor::_instanceMutex;
std::map<wxString, Operator> CalculatorProcessor::_operatorMap;

CalculatorProcessor* CalculatorProcessor::GetInstance()
{
    std::lock_guard lock(_instanceMutex);
    if (_instance == nullptr)
    {
        _instance = new CalculatorProcessor();
    }
    return _instance;
}

void CalculatorProcessor::DestroyInstance()
{
    std::lock_guard lock(_instanceMutex);
    if (_instance)
    {
        delete _instance;
        _instance = nullptr;
    }
}

void CalculatorProcessor::HandleNumberOrDecimal(const ButtonData& data, std::deque<Token>& tokens)
{
    if (tokens.empty() || tokens.back().IsOperator())
    {
        const auto value = data.IsDecimal() ? "0" + data.Label : data.Label;
        tokens.push_back(CreateNumberToken(value));
    }
    else if (tokens.back().IsNumber())
    {
        if (Token& lastToken = tokens.back(); lastToken.Value == "0" && !data.IsDecimal())
            lastToken.Value = data.Label;
        else
            lastToken.Value += data.Label;
    }
}

void CalculatorProcessor::HandleBinaryOperator(const ButtonData& data, std::deque<Token>& tokens)
{
    if (tokens.empty())
    {
        tokens.push_back(CreateNumberToken("0"));
    }

    if (tokens.back().IsOperator())
        tokens.back() = CreateOperatorToken(data.Label);
    else
        tokens.push_back(CreateOperatorToken(data.Label));
}

void CalculatorProcessor::HandleUnaryOperator(const ButtonData& data, std::deque<Token>& tokens)
{
    if (tokens.empty())
        return; // Nothing to apply to

    if (tokens.back().IsNumber())
    {
        const Token result = SolveUnary(tokens.back(), data.Label);
        tokens.back() = result;
    }
    else if (tokens.size() > 1)
    {
        if (tokens.size() > 1 && tokens[tokens.size() - 2].IsNumber())
        {
            const Token result = SolveUnary(tokens[tokens.size() - 2], data.Label);
            tokens.push_back(result);
        }
    }
}

void CalculatorProcessor::HandleNegation(std::deque<Token>& tokens)
{
    if (tokens.empty())
        return;

    if (tokens.back().IsNumber())
    {
        if (Token& numberToken = tokens.back(); numberToken.Value.StartsWith("-"))
            numberToken.Value = numberToken.Value.SubString(1, numberToken.Value.Length() - 1);
        else if (numberToken.Value != "0")
            numberToken.Value = "-" + numberToken.Value;
    }
    else if (tokens.back().IsOperator() && tokens.size() > 1)
    {
        if (Token& secondLastToken = tokens[tokens.size() - 2]; secondLastToken.IsNumber())
        {
            if (secondLastToken.Value.StartsWith("-"))
                secondLastToken.Value = secondLastToken.Value.SubString(1, secondLastToken.Value.Length() - 1);
            else if (secondLastToken.Value != "0")
                secondLastToken.Value = "-" + secondLastToken.Value;
        }
    }
}

Token CalculatorProcessor::CreateOperatorToken(const wxString& operatorValue)
{
    Token token;
    token.Type = Token::TYPE::OPERATOR;
    token.Value = operatorValue;
    token.Operator = _operatorMap[operatorValue];
    return token;
}

Token CalculatorProcessor::CreateNumberToken(const wxString& value)
{
    Token token;
    token.Type = Token::TYPE::NUMBER;
    token.Value = value;
    return token;
}

void CalculatorProcessor::RebuildEquationFromTokens(const std::deque<Token>& tokens)
{
    _equation.clear();

    for (const auto& token : tokens)
    {
        if (!_equation.IsEmpty())
            _equation += " ";

        _equation += token.Value;
    }

    if (_equation.IsEmpty())
        _equation = "0";
}

CalculatorProcessor::CalculatorProcessor()
{
    _instance = nullptr;
    _operatorMap = {
        {"+", {.Precedence = 1, .AppliesTo = 2}},
        {"-", {.Precedence = 1, .AppliesTo = 2}},
        {"*", {.Precedence = 2, .AppliesTo = 2}},
        {"/", {.Precedence = 2, .AppliesTo = 2}},
        {"%", {.Precedence = 2, .AppliesTo = 2}},
        {"SIN", {.Precedence = 4, .AppliesTo = 1}},
        {"COS", {.Precedence = 4, .AppliesTo = 1}},
        {"TAN", {.Precedence = 4, .AppliesTo = 1}},
        {"+/-", {.Precedence = 0, .AppliesTo = 1}}, // Special case for negation
    };
}

CalculatorProcessor::~CalculatorProcessor()
{
    _outputQueue.clear();
    _holdingQueue.clear();
    _equation.clear();
    _operatorMap.clear();
}

void CalculatorProcessor::AddToEquation(const ButtonData& data)
{
    std::deque<Token> tokens = GetTokens();

    if (data.IsNumber() || data.IsDecimal())
        HandleNumberOrDecimal(data, tokens);
    else if (data.IsBinary())
        HandleBinaryOperator(data, tokens);
    else if (data.IsUnary())
        HandleUnaryOperator(data, tokens);
    else if (data.IsNegate())
        HandleNegation(tokens);

    RebuildEquationFromTokens(tokens);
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

wxString CalculatorProcessor::GetEquation() const
{
    return _equation;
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

std::deque<Token> CalculatorProcessor::GetTokens() const
{
    wxStringTokenizer tokenizer(_equation);
    std::deque<Token> tokens;
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();
        double value;
        if (token.ToDouble(&value))
        {
            tokens.push_back(CreateNumberToken(token));
        }
        else if (_operatorMap.contains(token))
        {
            tokens.push_back(CreateOperatorToken(token));
        }
        else
        {
            Token newToken;
            newToken.Type = Token::TYPE::UNKNOWN;
            newToken.Value = token; // Keep the unknown token as is
            tokens.push_back(newToken);
        }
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

        if (token.IsNumber())
        {
            _outputQueue.push_back(token);
        }
        else if (token.IsOperator())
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
            if (!solutionStack.empty() && solutionStack.size() < output.Operator.AppliesTo)
            {
                // this handles situations like "5+" which is 10 or "9+9+" which is 36
                // mimics how Windows calculator works and some others I tested.
                solutionStack.push_front(solutionStack.front());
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
                    result = fmod(fmod(first, second) + second, second);
                }
                else return "Error: Invalid operator";

                solutionStack.push_front(result);
            }
            else if (output.IsUnary())
            {
                const double number = solutionStack.front(); solutionStack.pop_front();
                double result = 0;

                if (output.Value == "SIN") result = _isRadians ? sin(number) : sin(wxDegToRad(number));
                else if (output.Value == "COS") result = _isRadians? cos(number) : cos(wxDegToRad(number));
                else if (output.Value == "TAN") result = _isRadians ? tan(number) : tan(wxDegToRad(number));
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

    const wxString result = Solve();

    Token resultToken;
    resultToken.Type = Token::TYPE::NUMBER;
    resultToken.Value = result;

    return resultToken;
}
