#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

// ─────────────────────────────────────────
//  Stack Structure
// ─────────────────────────────────────────
struct Stack {
    char  items[MAX];
    int   pos[MAX];    // track position of each open bracket
    int   top;
};

void initStack(struct Stack* s) {
    s->top = -1;
}

int isEmpty(struct Stack* s) {
    return s->top == -1;
}

void push(struct Stack* s, char c, int position) {
    if (s->top == MAX - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    s->top++;
    s->items[s->top] = c;
    s->pos[s->top]   = position;
}

char pop(struct Stack* s) {
    if (isEmpty(s)) return '\0';
    return s->items[s->top--];
}

char peek(struct Stack* s) {
    if (isEmpty(s)) return '\0';
    return s->items[s->top];
}

int peekPos(struct Stack* s) {
    if (isEmpty(s)) return -1;
    return s->pos[s->top];
}

// ─────────────────────────────────────────
//  Utility Functions
// ─────────────────────────────────────────
int isOpen(char c) {
    return c == '(' || c == '[' || c == '{';
}

int isClose(char c) {
    return c == ')' || c == ']' || c == '}';
}

char getMatching(char c) {
    if (c == '(') return ')';
    if (c == '[') return ']';
    if (c == '{') return '}';
    if (c == ')') return '(';
    if (c == ']') return '[';
    if (c == '}') return '{';
    return '\0';
}

const char* bracketName(char c) {
    if (c == '(' || c == ')') return "Parenthesis";
    if (c == '[' || c == ']') return "Square Bracket";
    if (c == '{' || c == '}') return "Curly Brace";
    return "Unknown";
}

// ─────────────────────────────────────────
//  Print Error with Arrow Pointer
// ─────────────────────────────────────────
void printError(const char* str, int pos, const char* msg) {
    printf("\n  %s\n  ", str);
    for (int i = 0; i < pos; i++) printf(" ");
    printf("^\n");
    printf("  Error at position %d: %s\n", pos + 1, msg);
}

// ─────────────────────────────────────────
//  Main Validator
// ─────────────────────────────────────────
int validate(const char* str) {
    struct Stack s;
    initStack(&s);

    int len     = strlen(str);
    int errors  = 0;

    printf("\n  Input  : %s", str);
    printf("\n  Length : %d characters\n", len);
    printf("\n  --- Scanning ---\n");

    for (int i = 0; i < len; i++) {
        char c = str[i];

        if (isOpen(c)) {
            // Push opening bracket onto stack
            push(&s, c, i);
            printf("  [%2d] '%c' → Pushed  | Stack: ", i + 1, c);
            for (int k = 0; k <= s.top; k++)
                printf("%c ", s.items[k]);
            printf("\n");

        } else if (isClose(c)) {
            if (isEmpty(&s)) {
                // No matching open bracket
                char msg[100];
                sprintf(msg, "'%c' has no matching opening '%c'",
                        c, getMatching(c));
                printError(str, i, msg);
                errors++;
            } else {
                char top    = peek(&s);
                int  topPos = peekPos(&s);

                if (top == getMatching(c)) {
                    // Correct match — pop
                    pop(&s);
                    printf("  [%2d] '%c' → Matched with '%c' at pos %d | Stack: ",
                           i + 1, c, top, topPos + 1);
                    for (int k = 0; k <= s.top; k++)
                        printf("%c ", s.items[k]);
                    if (isEmpty(&s)) printf("(empty)");
                    printf("\n");
                } else {
                    // Mismatched bracket
                    char msg[150];
                    sprintf(msg, "Mismatched! '%c' (%s) does not close '%c' (%s) opened at pos %d",
                            c, bracketName(c),
                            top, bracketName(top),
                            topPos + 1);
                    printError(str, i, msg);
                    errors++;
                    pop(&s);  // Remove the unmatched open bracket
                }
            }
        }
    }

    // Check for unclosed brackets
    while (!isEmpty(&s)) {
        char  top    = peek(&s);
        int   topPos = peekPos(&s);
        char  msg[100];
        sprintf(msg, "'%c' (%s) at pos %d was never closed with '%c'",
                top, bracketName(top),
                topPos + 1, getMatching(top));
        printError(str, topPos, msg);
        errors++;
        pop(&s);
    }

    return errors;
}

// ─────────────────────────────────────────
//  Print Final Verdict
// ─────────────────────────────────────────
void printVerdict(const char* str, int errors) {
    printf("\n  ══════════════════════════════════\n");
    if (errors == 0) {
        printf("  ✔  VALID   — All brackets matched!\n");
    } else {
        printf("  ✘  INVALID — Found %d error(s)!\n", errors);
    }
    printf("  ══════════════════════════════════\n");
}

// ─────────────────────────────────────────
//  Run All Test Cases
// ─────────────────────────────────────────
void runTests() {
    const char* tests[] = {
        "({[]})",               // Valid
        "{[()]}",               // Valid
        "((()))",               // Valid
        "int main() { }",       // Valid
        "a[i] = (b+c) * {d}",   // Valid
        "({[}])",               // Invalid — mismatched
        "((())",                // Invalid — unclosed
        ")))((()",              // Invalid — extra close
        "{[}",                  // Invalid — wrong close
        "([)]",                 // Invalid — improper nesting
        "",                     // Empty — valid
        "(((",                  // Invalid — all unclosed
        "}}}"                   // Invalid — all extra close
    };

    int total = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < total; i++) {
        printf("\n╔══════════════════════════════════════╗");
        printf("\n║  Test Case %-3d                        ║", i + 1);
        printf("\n╚══════════════════════════════════════╝");

        if (strlen(tests[i]) == 0) {
            printf("\n  Input  : (empty string)");
            printf("\n  ══════════════════════════════════");
            printf("\n  ✔  VALID   — Empty string is valid!\n");
            printf("  ══════════════════════════════════\n");
            continue;
        }

        int errors = validate(tests[i]);
        printVerdict(tests[i], errors);
    }
}

// ─────────────────────────────────────────
//  Custom Input Mode
// ─────────────────────────────────────────
void customInput() {
    char str[MAX];
    printf("\nEnter a string to validate:\n> ");
    fgets(str, MAX, stdin);
    str[strcspn(str, "\n")] = '\0';  // Remove newline

    printf("\n╔══════════════════════════════════════╗");
    printf("\n║         VALIDATING YOUR INPUT        ║");
    printf("\n╚══════════════════════════════════════╝");

    int errors = validate(str);
    printVerdict(str, errors);
}

// ─────────────────────────────────────────
//  Main
// ─────────────────────────────────────────
int main() {
    printf("╔══════════════════════════════════════╗");
    printf("\n║   BRACKET / PARENTHESIS VALIDATOR    ║");
    printf("\n╚══════════════════════════════════════╝\n");

    int choice;
    printf("\n  1. Run All Test Cases");
    printf("\n  2. Enter Custom String");
    printf("\n\nEnter choice (1-2): ");
    scanf("%d", &choice);
    getchar();  // consume newline

    if (choice == 1)
        runTests();
    else if (choice == 2)
        customInput();
    else
        printf("Invalid choice!\n");

    printf("\n[DONE]\n");
    return 0;
}
