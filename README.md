# SWE Calculator

A Calculator application built with C++ and wxWidgets for a Software Engineering (C202506 Section 03.)

- Author: Mel Dommer

## Project Overview
This project is a desktop calculator app featuring a custom user interface and event-driven button handling. The calculator supports basic arithmetic, modulo, and trigonometric functions.

- I will just use radians for the trig functions, but I might add a toggle for degrees later.

---

## Getting Started
1. Clone the repository
2. Open `SWE_Calculator.sln` in Visual Studio
3. Build and run the project

Or:
1. Download the latest artifacts from the Actions tab on the main branch.

---

## Roadmap

### Part One: User Interface
- [x] Design calculator UI (pencil & paper mockups)

![Calculator UI](Docs/CalculatorUI.png)

- UI includes:
  - Text control (display)
  - Number buttons (0-9)
  - Binary operators: +, -, *, /, %
  - Unary operators: sin, cos, tan
  - Equals (=), Clear, Backspace/Delete
  - Decimal point, Negative sign
  - Degree and Radian toggle

| Shortcut Key | Function        |
|--------------|-----------------|
| R            | Radian mode     |
| D            | Degree mode     |
| Esc          | Clear           |
| Backspace    | Delete          |

### Part Two: Event Handling
- Create a new branch for event handling
- Implement event table for button clicks (no `Bind`)
- Button actions:
  - Add symbols/numbers to text control
  - Clear and backspace functionality
  - Evaluate expressions on equals (=)
- Support for simple calculations and unary operations
- Exception handling for invalid input and edge cases
- Merge event branch to main after completion

### Status
- [x] UI Design
- [x] UI Implementation
- [x] Event Handling
- [x] Exception Handling
- [x] Final Testing

---

### Part Three: Factory

- [x] Button Factory
  - Implement factory pattern for button creation
  - Ensure consistent styling across button types
  - Support customization options

### Part Four: Processor

- [X] Processor Singleton
  - Create singleton implementation for processor class
  - Add thread safety mechanisms
  - Implement resource management functionality

---

## License
This project is released under [The Unlicense](LICENSE).
