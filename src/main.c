#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_ASTERISK,
    TOKEN_SLASH,
    TOKEN_CARET,
    TOKEN_EXCLAIM,
    TOKEN_LEFT_PAREN,
    TOKEN_RIGHT_PAREN,
    TOKEN_NUMBER,
    TOKEN_ANS,
    TOKEN_E,
    TOKEN_PI,
    TOKEN_ABS,
    TOKEN_SQRT,
    TOKEN_LOG,
    TOKEN_LN,
    TOKEN_SIN,
    TOKEN_COS,
    TOKEN_TAN,
    TOKEN_ARCSIN,
    TOKEN_ARCCOS,
    TOKEN_ARCTAN,
    TOKEN_EXPR_END,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    double number;
} Token;

#define MAKE_TOKEN(type) (Token){type, NAN}
#define MAKE_NUM_TOKEN(value) (Token){TOKEN_NUMBER, value}

typedef enum {
    ASSOC_NONE,
    ASSOC_LEFT,
    ASSOC_RIGHT,
} Associativity;

typedef enum {
    PREC_NONE,
    PREC_TERM,
    PREC_FACTOR,
    PREC_NEGATE,
    PREC_EXPONENT,
    PREC_FACTORIAL,
} Precedence;

static const struct {
    Associativity assoc;
    Precedence prec_prefix;
    Precedence prec_infix;
} parse_info[] = {
    [TOKEN_PLUS] = {ASSOC_LEFT, PREC_NEGATE, PREC_TERM},
    [TOKEN_MINUS] = {ASSOC_LEFT, PREC_NEGATE, PREC_TERM},
    [TOKEN_ASTERISK] = {ASSOC_LEFT, PREC_NONE, PREC_FACTOR},
    [TOKEN_SLASH] = {ASSOC_LEFT, PREC_NONE, PREC_FACTOR},
    [TOKEN_CARET] = {ASSOC_RIGHT, PREC_NONE, PREC_EXPONENT},
    [TOKEN_EXCLAIM] = {ASSOC_NONE, PREC_NONE, PREC_FACTORIAL},
    [TOKEN_LEFT_PAREN] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_RIGHT_PAREN] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_NUMBER] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_ANS] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_E] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_PI] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_ABS] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_SQRT] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_LOG] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_LN] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_SIN] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_COS] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_TAN] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_ARCSIN] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_ARCCOS] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_ARCTAN] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_EXPR_END] = {ASSOC_NONE, PREC_NONE, PREC_NONE},
    [TOKEN_UNKNOWN] = {ASSOC_NONE, PREC_NONE, PREC_NONE}
};

static const char* start_c;
static const char* curr_c;
static Token curr_tok;

static double stack[256] = {};
static size_t stack_size = 0;

static double answer = 0.0;

bool push_operand(double value) {
    if (stack_size == 128) {
        return false;
    }

    stack[stack_size++] = value;
    return true;
}

bool pop_operand(double* value) {
    if (stack_size == 0) {
        return false;
    }

    *value = stack[--stack_size];
    return true;
}

static void next_token() {
    while (isspace((unsigned char)*curr_c)) {
        ++curr_c;
    }

    start_c = curr_c++;

    if (isdigit((unsigned char)*start_c) ||
        (*start_c == '.' && isdigit((unsigned char)*curr_c))) {
        char* num_end;
        double number = strtod(start_c, &num_end);
        curr_c = num_end;
        curr_tok = MAKE_NUM_TOKEN(number);
        return;
    }

    if (isalpha((unsigned char)*start_c)) {
        while (isalpha((unsigned char)*curr_c)) {
            ++curr_c;
        }

        size_t length = curr_c - start_c;

        switch (*start_c) {
        case 'A':
            if (length == 3 && memcmp(start_c + 1, "NS", 2) == 0) {
                curr_tok = MAKE_TOKEN(TOKEN_ANS);
                return;
            }
            break;
        case 'a':
            if (length == 3 && start_c[1] == 'b' && start_c[2] == 's') {
                curr_tok = MAKE_TOKEN(TOKEN_ABS);
                return;
            }
            
            if (length == 6 && memcmp(start_c + 1, "rc", 2) == 0) {
                switch (start_c[3]) {
                case 's':
                    if (memcmp(start_c + 4, "in", 2) == 0) {
                        curr_tok = MAKE_TOKEN(TOKEN_ARCSIN);
                        return;
                    }
                    break;
                case 'c':
                    if (memcmp(start_c + 4, "os", 2) == 0) {
                        curr_tok = MAKE_TOKEN(TOKEN_ARCCOS);
                        return;
                    }
                    break;
                case 't':
                    if (memcmp(start_c + 4, "an", 2) == 0) {
                        curr_tok = MAKE_TOKEN(TOKEN_ARCTAN);
                        return;
                    }
                    break;
                }
            }
            break;
        case 'c':
            if (length == 3 && memcmp(start_c + 1, "os", 2) == 0) {
                curr_tok = MAKE_TOKEN(TOKEN_COS);
                return;
            }
            break;
        case 'e':
            if (length == 1) {
                curr_tok = MAKE_TOKEN(TOKEN_E);
                return;
            }
            break;
        case 'l':
            if (length == 2 && start_c[1] == 'n') {
                curr_tok = MAKE_TOKEN(TOKEN_LN);
                return;
            }

            if (length == 3 && memcmp(start_c + 1, "og", 2) == 0) {
                curr_tok = MAKE_TOKEN(TOKEN_LOG);
                return;
            }
            break;
        case 'p':
            if (length == 2 && start_c[1] == 'i') {
                curr_tok = MAKE_TOKEN(TOKEN_PI);
                return;
            }
            break;
        case 's':
            if (length >= 3) {
                switch (start_c[1]) {
                case 'i':
                    if (length == 3 && start_c[2] == 'n') {
                        curr_tok = MAKE_TOKEN(TOKEN_SIN);
                        return;
                    }
                    break;
                case 'q':
                    if (length == 4 && memcmp(start_c + 2, "rt", 2) == 0) {
                        curr_tok = MAKE_TOKEN(TOKEN_SQRT);
                        return;
                    }
                    break;
                }
            }
            break;
        case 't':
            if (length == 3 && memcmp(start_c + 1, "an", 2) == 0) {
                curr_tok = MAKE_TOKEN(TOKEN_TAN);
                return;
            }
            break;
        }
    }

    switch (*start_c) {
    case '+':
        curr_tok = MAKE_TOKEN(TOKEN_PLUS);
        break;
    case '-':
        curr_tok = MAKE_TOKEN(TOKEN_MINUS);
        break;
    case '*':
        curr_tok = MAKE_TOKEN(TOKEN_ASTERISK);
        break;
    case '/':
        curr_tok = MAKE_TOKEN(TOKEN_SLASH);
        break;
    case '^':
        curr_tok = MAKE_TOKEN(TOKEN_CARET);
        break;
    case '!':
        curr_tok = MAKE_TOKEN(TOKEN_EXCLAIM);
        break;
    case '(':
        curr_tok = MAKE_TOKEN(TOKEN_LEFT_PAREN);
        break;
    case ')':
        curr_tok = MAKE_TOKEN(TOKEN_RIGHT_PAREN);
        break;
    case '\0':
        curr_tok = MAKE_TOKEN(TOKEN_EXPR_END);
        break;
    default:
        curr_tok = MAKE_TOKEN(TOKEN_UNKNOWN);
        break;
    }
}

static bool evaluate_prec(Precedence prec);

static bool evaluate_func(double (*func)(double)) {
    if (curr_tok.type != TOKEN_LEFT_PAREN) {
        return false;
    }

    next_token();

    if (!evaluate_prec(PREC_NONE)) {
        return false;
    }

    if (curr_tok.type != TOKEN_RIGHT_PAREN) {
        return false;
    }

    double value;
    if (!pop_operand(&value)) {
        return false;
    }

    if (!push_operand(func(value))) {
        return false;
    }

    next_token();
    return true;
}

// null denotation
// For parsing tokens expected to start an expression.
static bool evaluate_nud() {
    Token token = curr_tok;
    next_token();

    switch (token.type) {
    case TOKEN_PLUS:
        if (!evaluate_prec(parse_info[token.type].prec_prefix)) {
            return false;
        }
        return true;
    case TOKEN_MINUS: {
        if (!evaluate_prec(parse_info[token.type].prec_prefix)) {
            return false;
        }

        double value;
        if (!pop_operand(&value)) {
            return false;
        }

        if (!push_operand(-value)) {
            return false;
        }

        return true;
    }
    case TOKEN_LEFT_PAREN:
        if (!evaluate_prec(PREC_NONE)) {
            return false;
        }

        if (curr_tok.type != TOKEN_RIGHT_PAREN) {
            return false;
        }

        next_token();
        return true;
    case TOKEN_NUMBER:
        if (!push_operand(token.number)) {
            return false;
        }
        
        return true;
    case TOKEN_ANS:
        if (!push_operand(answer)) {
            return false;
        }
        
        return true;
    case TOKEN_E:
        if (!push_operand(2.71828182845904523536)) {
            return false;
        }
        
        return true;
    case TOKEN_PI:
        if (!push_operand(3.14159265358979323846)) {
            return false;
        }
        
        return true;
    // Function parsing is a bit of hack
    // because, properly, they should be
    // evaluated in led by using the
    // opening parentheses.
    // I get away with it here because all functions
    // only have one parameter and function currying
    // isn't relevant to this program.
    case TOKEN_ABS:
        if (!evaluate_func(fabs)) {
            return false;
        }

        return true;
    case TOKEN_SQRT:
        if (!evaluate_func(sqrt)) {
            return false;
        }

        return true;
    case TOKEN_LOG:
        if (!evaluate_func(log10)) {
            return false;
        }

        return true;
    case TOKEN_LN:
        if (!evaluate_func(log)) {
            return false;
        }

        return true;
    case TOKEN_SIN:
        if (!evaluate_func(sin)) {
            return false;
        }

        return true;
    case TOKEN_COS:
        if (!evaluate_func(cos)) {
            return false;
        }

        return true;
    case TOKEN_TAN:
        if (!evaluate_func(tan)) {
            return false;
        }

        return true;
    case TOKEN_ARCSIN:
        if (!evaluate_func(asin)) {
            return false;
        }

        return true;
    case TOKEN_ARCCOS:
        if (!evaluate_func(acos)) {
            return false;
        }

        return true;
    case TOKEN_ARCTAN:
        if (!evaluate_func(atan)) {
            return false;
        }

        return true;
    default:
        return false;
    }
}

// left denotation
// For parsing tokens expected to continue an expression.
static bool evaluate_led() {
    Token op = curr_tok;
    next_token();

    double lhs;
    if (!pop_operand(&lhs)) {
        return false;
    }

    // factorial
    if (op.type == TOKEN_EXCLAIM) {
        if (!push_operand(tgamma(lhs + 1.0))) {
            return false;
        }

        return true;
    }

    // Ensure right to left evaluation for right associative operators.
    if (parse_info[op.type].assoc == ASSOC_RIGHT) {
        // Subtracting one ensures that the calculator evaluates all other
        // same precedence right associative operations on the right hand side first
        // because their precedence will be greater than their precedence minus one.
        if (!evaluate_prec(parse_info[op.type].prec_infix - 1)) {
            return false;
        }
    } else {
        if (!evaluate_prec(parse_info[op.type].prec_infix)) {
            return false;
        }
    }

    double rhs;
    if (!pop_operand(&rhs)) {
        return false;
    }

    switch (op.type) {
    case TOKEN_PLUS:
        lhs += rhs;
        break;
    case TOKEN_MINUS:
        lhs -= rhs;
        break;
    case TOKEN_ASTERISK:
        lhs *= rhs;
        break;
    case TOKEN_SLASH:
        lhs /= rhs;
        break;
    case TOKEN_CARET:
        lhs = pow(lhs, rhs);
        break;
    default:
        return false;
    }

    if (!push_operand(lhs)) {
        return false;
    }

    return true;
}

static bool evaluate_prec(Precedence prec) {
    if (!evaluate_nud()) {
        return false;
    }

    // Find and evaluate operations with higher precedence first
    // before evaluating the current one.
    while (prec < parse_info[curr_tok.type].prec_infix) {
        if (!evaluate_led()) {
            return false;
        }
    }

    return true;
}

static bool evaluate(const char* expr) {
    stack_size = 0;

    curr_c = expr;
    next_token();

    if (!evaluate_prec(PREC_NONE)) {
        return false;
    }

    if (curr_tok.type != TOKEN_EXPR_END || stack_size != 1) {
        return false;
    }

    pop_operand(&answer);

    return true;
}

static void eval_and_print(const char* expr) {
    if (!evaluate(expr)) {
        printf("SYNTAX ERROR\n");
    } else {
        printf("%.*g\n", DBL_DIG, answer);
    }
}

int main(int argc, char** argv) {
    if (argc > 1) {
        // This path runs when the program is invoked with args.
        // It will just simply evaluate the first arg as an expression.
        eval_and_print(argv[1]);
    } else {
        char input[256];

        while (true) {
            printf(">> ");
            fflush(stdout); // flush to ensure input arrows display

            if (fgets(input, sizeof(input), stdin) == NULL) {
                if (ferror(stdin)) {
                    perror("ERROR READING INPUT");
                    return EXIT_FAILURE;
                }

                break;
            }

            size_t length = strlen(input);
            // unlikely case that input is completely empty (should have at least one newline)
            if (length == 0) {
                continue;
            }

            if (input[length - 1] == '\n') {
                input[--length] = '\0';
                // another zero length check because the removed newline counts as one character
                if (length == 0) {
                    continue;
                }
            } else if (length == sizeof(input) - 1) {
                printf("INPUT TOO LONG\n");

                // get and discard any remaining input
                int c;
                while ((c = fgetc(stdin)) != '\n' && c != EOF) {
                    continue;
                }

                continue;
            }

            // users can enter 'exit' to quit the program
            if (length == 4 && memcmp(input, "exit", 4) == 0) {
                return EXIT_SUCCESS;
            }

            eval_and_print(input);
        }
    }

    return EXIT_SUCCESS;
}