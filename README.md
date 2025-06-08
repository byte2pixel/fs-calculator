# SWE Calculator

A Calculator application built with C++ and wxWidgets for a Software Engineering (C202506 Section 03.)

- Author: Mel Dommer

## Project Overview
This project is a desktop calculator app featuring a custom user interface and event-driven button handling. The calculator supports basic arithmetic, modulo, and trigonometric functions.

- I will just use radians for the trig functions, but I might add a toggle for degrees later.

---

## Roadmap

### Part One: User Interface
- [x] Design calculator UI (pencil & paper mockups)

![Calculator UI Design](Docs/SWE%20Calculator%202025-06-08%2014.09.54..svg)

- UI includes:
  - Text control (display)
  - Number buttons (0-9)
  - Binary operators: +, -, *, /, %
  - Unary operators: sin, cos, tan
  - Equals (=), Clear, Backspace/Delete
  - Decimal point, Negative sign
- Implement UI layout in a new branch (UI work)
- Merge UI branch to main after completion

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

---

## Status
- [x] UI Design
- [ ] UI Implementation
- [ ] Event Handling
- [ ] Exception Handling
- [ ] Final Testing

---

## Getting Started
1. Clone the repository
2. Open `SWE_Calculator.sln` in Visual Studio
3. Build and run the project

---

## License
This project is released under [The Unlicense](LICENSE).
