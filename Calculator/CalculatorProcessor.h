#pragma once
#include "wx/wx.h"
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
    bool _isRadians = true;

    /**
     * Handles the addition of a unary operator to the current equation.
     * @param data The button data containing the operator value.
     * @param tokens The deque of tokens representing the current equation.
     * @note This will apply the unary operator to the last number in the equation,
     * or if the last token is an operator it will apply the unary operator to the previous number.
     */
    void HandleUnaryOperator(const ButtonData& data, std::deque<Token>& tokens);

    /**
     * Rebuilds the equation string from the current tokens.
     * @param tokens The deque of tokens representing the current equation.
     * @note This will clear the current equation and rebuild it from the tokens.
     * This is in case the equation is modified directly, like when a unary operator is applied.
     */
    void RebuildEquationFromTokens(const std::deque<Token>& tokens);

    /**
     * Solves the equation represented by the current tokens.
     * @return The result of the equation as a string.
     * @note This will evaluate the expression using the Shunting Yard algorithm and return the result.
     */
    wxString Solve();

    /**
     * Solves a unary operation on a given operand.
     * @param operand The operand to apply the unary operation to.
     * @param operatorValue The operator to apply (e.g., "SIN", "COS", "TAN").
     * @return A Token representing the result of the unary operation.
     */
    Token SolveUnary(const Token& operand, const wxString& operatorValue);

    /**
     * Tokenizes the current equation string into a deque of tokens.
     * @return A deque of tokens representing the current equation.
     */
    [[nodiscard]] std::deque<Token> GetTokens() const;
protected:
    CalculatorProcessor();
    ~CalculatorProcessor();
public:
    CalculatorProcessor(const CalculatorProcessor&) = delete;
    CalculatorProcessor& operator=(const CalculatorProcessor&) = delete;
    CalculatorProcessor(CalculatorProcessor&&) = delete;
    CalculatorProcessor& operator=(CalculatorProcessor&&) = delete;

    /**
     * Gets the singleton instance of the CalculatorProcessor.
     * @return The singleton instance of the CalculatorProcessor.
     */
    static CalculatorProcessor *GetInstance();

    /**
     * Destroys the singleton instance of the CalculatorProcessor.
     * @note This is called when the application is closing.
     */
    static void DestroyInstance();

    /**
     * Adds a button's data to the current equation.
     * @param data The button data to add to the equation.
     */
    void AddToEquation(const ButtonData& data);

    /**
     * Clears the current equation.
     * @note This will reset the equation to "0".
     */
    void ClearEquation();

    /**
     * Sets the current equation to a specific string.
     * @param equation The equation to set.
     * @note this is used by the display to set the equation directly,
     * for when the equal button is pressed so the next equation starts from the result.
     */
    void SetEquation(const wxString& equation);

    /**
     * Gets the current equation as a string.
     * @return The current equation.
     * @note this equation has is not sanitized and will contain spaces between tokens.
     */
    [[nodiscard]] wxString GetEquation() const;

    /**
     * Deletes the last character from the current equation.
     * @return The updated equation after deletion.
     */
    wxString DeleteLastCharacter();

    /**
     * Evaluates the current equation and returns the result.
     * @return The result of the evaluation as a string.
     */
    wxString EvaluateExpression();

    /**
     * Sets whether the calculator is in radians mode.
     * @param isRadians True if the calculator should use radians, false for degrees.
     * @note This is switched when the user uses the menu or keyboard shortcuts to switch modes.
     */
    static void SetIsRadians(const bool isRadians) { _instance->_isRadians = isRadians; }
};
