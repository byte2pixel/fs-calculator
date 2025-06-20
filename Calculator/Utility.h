#pragma once
#include <crtdbg.h>
#include <wx/gdicmn.h>

/**
 * @brief Memory leak detector code from previous FS classes.
 */
inline void MemoryLeakDetector()
{
#if defined _MSC_VER && defined _DEBUG

    // Change this number to the line number the Output window shows you
    // to follow a memory leak. Put -1 to disable.
#define MEMORY_LEAK_LINE (-1)

    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
    _CrtSetBreakAlloc(MEMORY_LEAK_LINE);

#endif
}

enum : uint16_t
{
    KEYPAD_0_ID = 10000,
    KEYPAD_1_ID = 10001,
    KEYPAD_2_ID = 10002,
    KEYPAD_3_ID = 10003,
    KEYPAD_4_ID = 10004,
    KEYPAD_5_ID = 10005,
    KEYPAD_6_ID = 10006,
    KEYPAD_7_ID = 10007,
    KEYPAD_8_ID = 10008,
    KEYPAD_9_ID = 10009,
    KEYPAD_ADD_ID = 10010,
    KEYPAD_SUBTRACT_ID = 10011,
    KEYPAD_MULTIPLY_ID = 10012,
    KEYPAD_DIVIDE_ID = 10013,
    KEYPAD_MODULO_ID = 10014,
    KEYPAD_SIN_ID = 10015,
    KEYPAD_COS_ID = 10016,
    KEYPAD_TAN_ID = 10017,
    KEYPAD_EQUAL_ID = 10018,
    KEYPAD_CLEAR_ID = 10019,
    KEYPAD_BACKSPACE_ID = 10020,
    KEYPAD_DECIMAL_ID = 10021,
    KEYPAD_NEGATE_ID = 10022,

    DISPLAY_ID = 20000,

    MENU_OPTIONS_RADIANS = 30000,
    MENU_OPTIONS_DEGREES = 30001,
    MENU_OPTIONS_CLEAR = 30002,
    MENU_OPTIONS_DELETE = 30003,
};

enum class BUTTON_TYPE : uint8_t
{
    UNKNOWN,
    NUMBER,
    DECIMAL,
    CLEAR,
    BACKSPACE,
    NEGATE,
    UNARY_OPERATOR,
    BINARY_OPERATOR,
    EQUAL,
};

struct ButtonData
{
    int Id;
    wxString Label;
    BUTTON_TYPE Type = BUTTON_TYPE::NUMBER;

    [[nodiscard]] bool IsNumber() const { return Type == BUTTON_TYPE::NUMBER; }
    [[nodiscard]] bool IsDecimal() const { return Type == BUTTON_TYPE::DECIMAL; }
    [[nodiscard]] bool IsClear() const { return Type == BUTTON_TYPE::CLEAR; }
    [[nodiscard]] bool IsBackspace() const { return Type == BUTTON_TYPE::BACKSPACE; }
    [[nodiscard]] bool IsNegate() const { return Type == BUTTON_TYPE::NEGATE; }
    [[nodiscard]] bool IsUnary() const { return Type == BUTTON_TYPE::UNARY_OPERATOR; }
    [[nodiscard]] bool IsBinary() const { return Type == BUTTON_TYPE::BINARY_OPERATOR; }
    [[nodiscard]] bool IsEqual() const { return Type == BUTTON_TYPE::EQUAL; }

    [[nodiscard]] bool IsUnknown() const { return Type == BUTTON_TYPE::UNKNOWN; }
};

struct Operator
{
    unsigned int Precedence = 0;
    unsigned int AppliesTo = 0;
};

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

    [[nodiscard]] bool IsOperator() const { return Type == TYPE::OPERATOR; }
    [[nodiscard]] bool IsBinary() const { return Type == TYPE::OPERATOR && Operator.AppliesTo == 2; }
    [[nodiscard]] bool IsUnary() const { return Type == TYPE::OPERATOR && Operator.AppliesTo == 1; }
    [[nodiscard]] bool IsUnknown() const { return Type == TYPE::UNKNOWN; }
    [[nodiscard]] bool IsNumber() const { return Type == TYPE::NUMBER; }
};

namespace FontUtils
{
    struct FontSizeBreakpoint {
        int MinSize;    // Minimum of width or height
        int FontSize;
    };

    // Font size breakpoints for responsive text
    static const FontSizeBreakpoint FontBreakpoints[] = {
        {.MinSize = 0, .FontSize = 18},
        {.MinSize = 80, .FontSize = 24},
        {.MinSize = 100, .FontSize = 32},
        {.MinSize = 120, .FontSize = 40},
        {.MinSize = 140, .FontSize = 48}
    };

    static constexpr int NumBreakpoints = sizeof(FontBreakpoints) / sizeof(FontSizeBreakpoint);

    /**
     * @brief Get the appropriate font size based on control dimensions
     * @param size The size of the control
     * @return The font size to use
     */
    inline int GetResponsiveFontSize(const wxSize& size) {
        const int minDim = std::min(size.GetWidth(), size.GetHeight());
        int fontSize = FontBreakpoints[0].FontSize;

        for (int i = 0; i < NumBreakpoints; i++) {
            if (minDim >= FontBreakpoints[i].MinSize) {
                fontSize = FontBreakpoints[i].FontSize;
            } else {
                break;
            }
        }
        return fontSize;
    }
}
