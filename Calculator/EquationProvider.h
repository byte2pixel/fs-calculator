#pragma once
#include <deque>
#include <wx/string.h>

#include "Utility.h"


class EquationProvider
{
    wxString _equation = "";
    std::unordered_map<wxString, Operator> _operatorMap = {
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

public:
    EquationProvider() = default;
    ~EquationProvider() = default;
    EquationProvider(const EquationProvider&) = delete;
    EquationProvider& operator=(const EquationProvider&) = delete;
    EquationProvider(EquationProvider&&) = delete;
    EquationProvider& operator=(EquationProvider&&) = delete;

    void AddToEquation(const ButtonData& data);
    void ClearEquation();
    void SetEquation(const wxString& equation);
    void DeleteLastCharacter();
    [[nodiscard]] wxString GetEquation() const;
    [[nodiscard]] std::deque<Token> GetTokens();
};
