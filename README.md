# Console Calculator
A small C program that evaluates math expressions from console input. It supports various math operations and using parentheses for grouping.
It uses Pratt parsing to parse input and a stack to store evaluation temporaries.

# Supported Operations
| Syntax | Name |
| :--- | :--- |
| `x + y` | addition |
| `x - y` | subtraction |
| `x * y` | multiplication |
| `x / y` | division |
| `x^y` | exponentiation |
| `+x` | unary plus |
| `-x` | unary minus (negation) |
| `x!` | factorial |
| `abs(x)` | absolute value |
| `sqrt(x)` | square root |
| `log(x)` | base 10 logarithm |
| `ln(x)` | natural logarithm |
| `sin(x)` | sine |
| `cos(x)` | cosine |
| `tan(x)` | tangent |
| `arcsin(x)` | inverse sine |
| `arccos(x)` | inverse cosine |
| `arctan(x)` | inverse tangent |
| `e` | Euler's number |
| `pi` | π |
| `ANS` | result of the previous evaluation |

# Example Inputs
| Expression | Expected Result |
| :--- | :--- |
| `36.597 + 694 * -0.42` | `-254.883` |
| `14 * (3 + 17)` | `280` |
| `(5.6124e3 - -7342.353) / -93.43e-2` | `-13865.7315637376` |
| `3!^5 / 99^-0.25` | `24528.1645236405` |
| `log(abs(-pi) - 3^0.1)` | `0.306525703476` |
| `sqrt(ln(e^64))!` | `40320` |
| `arccos(cos(pi / 3))` | `1.0471975511966` |
