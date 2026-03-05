#include <stdio.h>

int mathOperation(const int a, const int b, const char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '%': return a % b;

        default:
            return 0;
    }
};

int main() {
    int a, b;
    char c;

    printf("Enter two integer numbers and operation (+, -): ");
    scanf("%d %d %c", &a, &b, &c);

    printf("The sum = %d\n", mathOperation(a, b, c));

    return 0;
}
