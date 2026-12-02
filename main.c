#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPRESSION 1024
#define MAX_STACK 1024
#define MAX_TOKENS 1024

typedef struct {
    char items[MAX_STACK];
    int top;
} CharStack;

typedef struct {
    double items[MAX_STACK];
    int top;
} NumberStack;

typedef struct {
    int is_number;
    char operation;
    double value;
    char text[MAX_EXPRESSION + 1];
} PostfixToken;

typedef struct {
    char token[MAX_EXPRESSION + 1];
    char operation[32];
    int stack_size;
    double stack[MAX_STACK];
} EvaluationStep;

static PostfixToken postfix[MAX_TOKENS];
static int postfix_count;
static EvaluationStep steps[MAX_TOKENS];
static int step_count;

static int isEmpty(const CharStack *stack) {
    return stack->top == -1;
}

static int isFull(const CharStack *stack) {
    return stack->top == MAX_STACK - 1;
}

static int push(CharStack *stack, char value) {
    if (isFull(stack)) {
        return 0;
    }
    stack->items[++stack->top] = value;
    return 1;
}

static int pop(CharStack *stack, char *value) {
    if (isEmpty(stack)) {
        return 0;
    }
    *value = stack->items[stack->top--];
    return 1;
}

static int peek(const CharStack *stack, char *value) {
    if (isEmpty(stack)) {
        return 0;
    }
    *value = stack->items[stack->top];
    return 1;
}

static int pushNumber(NumberStack *stack, double value) {
    if (stack->top == MAX_STACK - 1) {
        return 0;
    }
    stack->items[++stack->top] = value;
    return 1;
}

static int popNumber(NumberStack *stack, double *value) {
    if (stack->top == -1) {
        return 0;
    }
    *value = stack->items[stack->top--];
    return 1;
}

static int addNumberToken(const char *text, size_t length, double value) {
    if (postfix_count >= MAX_TOKENS) {
        return 0;
    }
    postfix[postfix_count].is_number = 1;
    postfix[postfix_count].value = value;
    postfix[postfix_count].operation = '\0';
    memcpy(postfix[postfix_count].text, text, length);
    postfix[postfix_count].text[length] = '\0';
    postfix_count++;
    return 1;
}

static int addOperatorToken(char operation) {
    if (postfix_count >= MAX_TOKENS) {
        return 0;
    }
    postfix[postfix_count].is_number = 0;
    postfix[postfix_count].operation = operation;
    postfix[postfix_count].value = 0;
    if (operation == '~') {
        strcpy(postfix[postfix_count].text, "NEG");
    } else if (operation == '#') {
        strcpy(postfix[postfix_count].text, "POS");
    } else {
        postfix[postfix_count].text[0] = operation;
        postfix[postfix_count].text[1] = '\0';
    }
    postfix_count++;
    return 1;
}

static int precedence(char operation) {
    if (operation == '^') return 4;
    if (operation == '~' || operation == '#') return 3;
    if (operation == '*' || operation == '/' || operation == '%') return 2;
    return 1;
}

static int isOperator(char value) {
    return value == '+' || value == '-' || value == '*' ||
           value == '/' || value == '%' || value == '^';
}

static int addOperatorFromStack(CharStack *stack) {
    char operation;
    if (!pop(stack, &operation)) {
        return 0;
    }
    return addOperatorToken(operation);
}

static int convertToPostfix(const char *expression, char *error, size_t error_size) {
    CharStack operators = {{0}, -1};
    size_t index = 0;
    int expect_operand = 1;
    postfix_count = 0;

    while (expression[index] != '\0') {
        char current = expression[index];
        if (isspace((unsigned char)current)) {
            index++;
            continue;
        }

        if (expect_operand && (current == '+' || current == '-')) {
            if (!push(&operators, current == '-' ? '~' : '#')) {
                snprintf(error, error_size, "Operator stack overflow");
                return 0;
            }
            index++;
            continue;
        }

        if (expect_operand && current == '(') {
            if (!push(&operators, '(')) {
                snprintf(error, error_size, "Operator stack overflow");
                return 0;
            }
            index++;
            continue;
        }

        if (isdigit((unsigned char)current) || current == '.') {
            size_t start = index;
            size_t dot_count = 0;
            size_t digit_count = 0;
            char number_text[MAX_EXPRESSION + 1];
            char *end_pointer;
            double value;

            if (!expect_operand) {
                snprintf(error, error_size, "Invalid expression: missing operator");
                return 0;
            }
            while (isdigit((unsigned char)expression[index]) || expression[index] == '.') {
                if (expression[index] == '.') dot_count++;
                else digit_count++;
                index++;
            }
            if (dot_count > 1 || digit_count == 0) {
                snprintf(error, error_size, "Invalid number");
                return 0;
            }
            memcpy(number_text, expression + start, index - start);
            number_text[index - start] = '\0';
            value = strtod(number_text, &end_pointer);
            if (*end_pointer != '\0' || !isfinite(value)) {
                snprintf(error, error_size, "Invalid number");
                return 0;
            }
            if (!addNumberToken(number_text, index - start, value)) {
                snprintf(error, error_size, "Expression has too many tokens");
                return 0;
            }
            expect_operand = 0;
            continue;
        }

        if (current == ')' && !expect_operand) {
            char top;
            while (peek(&operators, &top) && top != '(') {
                if (!addOperatorFromStack(&operators)) {
                    snprintf(error, error_size, "Postfix expression is too large");
                    return 0;
                }
            }
            if (!peek(&operators, &top)) {
                snprintf(error, error_size, "Unbalanced parentheses");
                return 0;
            }
            pop(&operators, &top);
            index++;
            expect_operand = 0;
            continue;
        }

        if (isOperator(current) && !expect_operand) {
            char top;
            while (peek(&operators, &top) && top != '(' &&
                   (precedence(top) > precedence(current) ||
                    (precedence(top) == precedence(current) && current != '^'))) {
                if (!addOperatorFromStack(&operators)) {
                    snprintf(error, error_size, "Postfix expression is too large");
                    return 0;
                }
            }
            if (!push(&operators, current)) {
                snprintf(error, error_size, "Operator stack overflow");
                return 0;
            }
            index++;
            expect_operand = 1;
            continue;
        }

        if (current == '(' || current == ')') {
            snprintf(error, error_size, "Invalid expression near parentheses");
        } else if (isOperator(current)) {
            snprintf(error, error_size, "Invalid expression near operator '%c'", current);
        } else {
            snprintf(error, error_size, "Invalid character '%c'", current);
        }
        return 0;
    }

    if (postfix_count == 0) {
        snprintf(error, error_size, "Expression cannot be empty");
        return 0;
    }
    if (expect_operand) {
        snprintf(error, error_size, "Invalid expression: expected a number or parenthesis");
        return 0;
    }
    while (!isEmpty(&operators)) {
        char top;
        peek(&operators, &top);
        if (top == '(') {
            snprintf(error, error_size, "Unbalanced parentheses");
            return 0;
        }
        if (!addOperatorFromStack(&operators)) {
            snprintf(error, error_size, "Postfix expression is too large");
            return 0;
        }
    }
    return 1;
}

static void saveStep(const char *token, const char *operation, const NumberStack *stack) {
    EvaluationStep *step;
    int index;
    if (step_count >= MAX_TOKENS) return;
    step = &steps[step_count++];
    snprintf(step->token, sizeof(step->token), "%s", token);
    snprintf(step->operation, sizeof(step->operation), "%s", operation);
    step->stack_size = stack->top + 1;
    for (index = 0; index <= stack->top; index++) {
        step->stack[index] = stack->items[index];
    }
}

static int evaluatePostfix(double *answer, char *error, size_t error_size) {
    NumberStack values = {{0}, -1};
    int index;
    step_count = 0;

    for (index = 0; index < postfix_count; index++) {
        PostfixToken *token = &postfix[index];
        double left, right, result;
        char operation_description[32];

        if (token->is_number) {
            if (!pushNumber(&values, token->value)) {
                snprintf(error, error_size, "Value stack overflow");
                return 0;
            }
            saveStep(token->text, "push", &values);
            continue;
        }

        if (token->operation == '~' || token->operation == '#') {
            if (!popNumber(&values, &right)) {
                snprintf(error, error_size, "Invalid expression: value stack underflow");
                return 0;
            }
            result = token->operation == '~' ? -right : right;
            snprintf(operation_description, sizeof(operation_description), "pop 1, push result");
        } else {
            if (!popNumber(&values, &right) || !popNumber(&values, &left)) {
                snprintf(error, error_size, "Invalid expression: value stack underflow");
                return 0;
            }
            switch (token->operation) {
                case '+': result = left + right; break;
                case '-': result = left - right; break;
                case '*': result = left * right; break;
                case '/':
                    if (right == 0.0) {
                        snprintf(error, error_size, "Division by zero");
                        return 0;
                    }
                    result = left / right;
                    break;
                case '%':
                    if (right == 0.0) {
                        snprintf(error, error_size, "Modulo by zero");
                        return 0;
                    }
                    result = fmod(left, right);
                    break;
                case '^': result = pow(left, right); break;
                default:
                    snprintf(error, error_size, "Unknown operator");
                    return 0;
            }
            snprintf(operation_description, sizeof(operation_description), "pop 2, push result");
        }
        if (!isfinite(result)) {
            snprintf(error, error_size, "Result is outside the supported numeric range");
            return 0;
        }
        if (!pushNumber(&values, result)) {
            snprintf(error, error_size, "Value stack overflow");
            return 0;
        }
        saveStep(token->text, operation_description, &values);
    }

    if (values.top != 0) {
        snprintf(error, error_size, "Invalid expression: extra values remain on the stack");
        return 0;
    }
    *answer = values.items[0];
    return 1;
}

static void printJsonString(const char *text) {
    const unsigned char *character = (const unsigned char *)text;
    putchar('"');
    while (*character != '\0') {
        if (*character == '"' || *character == '\\') {
            putchar('\\');
            putchar(*character);
        } else if (*character < 0x20) {
            printf("\\u%04x", *character);
        } else {
            putchar(*character);
        }
        character++;
    }
    putchar('"');
}

static void printJsonNumber(double value) {
    if (value == 0.0) value = 0.0;
    printf("%.15g", value);
}

static void printSuccess(double answer) {
    int index;
    printf("{\"postfix\":");
    {
        char output[MAX_TOKENS * 4 + 1];
        size_t used = 0;
        output[0] = '\0';
        for (index = 0; index < postfix_count; index++) {
            size_t length = strlen(postfix[index].text);
            if (index > 0) output[used++] = ' ';
            memcpy(output + used, postfix[index].text, length);
            used += length;
        }
        output[used] = '\0';
        printJsonString(output);
    }
    printf(",\"result\":");
    printJsonNumber(answer);
    printf(",\"steps\":[");
    for (index = 0; index < step_count; index++) {
        int stack_index;
        if (index > 0) putchar(',');
        printf("{\"token\":");
        printJsonString(steps[index].token);
        printf(",\"operation\":");
        printJsonString(steps[index].operation);
        printf(",\"stack\":[");
        for (stack_index = 0; stack_index < steps[index].stack_size; stack_index++) {
            if (stack_index > 0) putchar(',');
            putchar('"');
            {
                char value[64];
                snprintf(value, sizeof(value), "%.15g", steps[index].stack[stack_index]);
                fputs(value, stdout);
            }
            putchar('"');
        }
        printf("]}");
    }
    printf("]}\n");
}

int main(int argc, char **argv) {
    char expression[MAX_EXPRESSION + 1];
    char error[160];
    double answer;

    if (argc > 1) {
        if (strlen(argv[1]) > MAX_EXPRESSION) {
            fprintf(stderr, "Expression is too long (maximum %d characters)", MAX_EXPRESSION);
            return 1;
        }
        strcpy(expression, argv[1]);
    } else if (fgets(expression, sizeof(expression), stdin) == NULL) {
        fprintf(stderr, "No expression provided");
        return 1;
    }
    expression[strcspn(expression, "\r\n")] = '\0';

    if (!convertToPostfix(expression, error, sizeof(error))) {
        fprintf(stderr, "%s", error);
        return 1;
    }
    if (!evaluatePostfix(&answer, error, sizeof(error))) {
        fprintf(stderr, "%s", error);
        return 1;
    }
    printSuccess(answer);
    return 0;
}
