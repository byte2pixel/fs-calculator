#pragma once
#include <deque>
#include <map>
#include <wx/string.h>
#include "Utility.h"
#include "mutex"

class CalculatorProcessor
{
private:
    static CalculatorProcessor* _instance;
    static std::mutex _instanceMutex;
    static std::map<wxString, Operator> _operatorMap;

    /**
     * Creates a token representing an operator.
     * @param operatorValue The operator (Like: "+", "-", "*", "/").
     * @return A Token object representing the operator.
     */
    static Token CreateOperatorToken(const wxString& operatorValue);
    /**
     * Creates a token representing a number.
     * @param value The number as a string.
     * @return A Token object representing the number.
     */
    static Token CreateNumberToken(const wxString& value);
    /**
     * Handles the addition of a number or decimal to the current equation.
     * @param data The button data containing the value to add.
     * @param tokens The deque of tokens representing the current equation.
     * @note the tokens are needed to handle cases like "0." or "0.5" correctly.
     */
    static void HandleNumberOrDecimal(const ButtonData& data, std::deque<Token>& tokens);
    /**
     * Handles the negation of the last number in the equation.
     * @param tokens The deque of tokens representing the current equation.
     * @note This will negate the last number in the equation, or if the last token is an operator
     * it will negate the previous number.
     */
    static void HandleNegation(std::deque<Token>& tokens);
    /**
     * Handles the addition of a binary operator to the current equation.
     * @param data The button data containing the operator value.
     * @param tokens The deque of tokens representing the current equation.
     * @note This will add the operator to the equation, or replace the last operator if one exists.
     * additionally if there are no tokens, it will add a "0" before the operator.
     */
    static void HandleBinaryOperator(const ButtonData& data, std::deque<Token>& tokens);

    std::deque<Token> _holdingQueue;
    std::deque<Token> _outputQueue;
    wxString _equation = "";

    /**
     * Handles the addition of a unary operator to the current equation.
     * @param data The button data containing the operator value.
     * @param tokens The deque of tokens representing the current equation.
     * @note This will apply the unary operator to the last number in the equation,
     * or if the last token is an operator it will apply the unary operator to the previous number.
     */
    void HandleUnaryOperator(const ButtonData& data, std::deque<Token>& tokens);
    void RebuildEquationFromTokens(const std::deque<Token>& tokens);
    wxString Solve();
    Token SolveUnary(const Token& operand, const wxString& operatorValue);
    std::deque<Token> GetTokens() const;
protected:
    CalculatorProcessor();
    ~CalculatorProcessor();
public:
    CalculatorProcessor(const CalculatorProcessor&) = delete;
    CalculatorProcessor& operator=(const CalculatorProcessor&) = delete;
    CalculatorProcessor(CalculatorProcessor&&) = delete;
    CalculatorProcessor& operator=(CalculatorProcessor&&) = delete;

    static CalculatorProcessor *GetInstance();

    void AddToEquation(const ButtonData& data);
    void ClearEquation();
    void SetEquation(const wxString& equation);
    [[nodiscard]] wxString GetEquation() const;
    wxString DeleteLastCharacter();
    wxString EvaluateExpression();
};
