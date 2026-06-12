#include <stdio.h>

int main(void) {
    double firstNumber;
    double secondNumber;
    char operation;
    double result;

    printf("Simple Calculator\n");
    printf("Enter an expression like: 12.5 + 3\n");
    printf("Supported operations: + - * /\n\n");

    printf("Enter first number: ");
    if (scanf("%lf", &firstNumber) != 1) {
        printf("Invalid number.\n");
        return 1;
    }

    printf("Enter operator: ");
    if (scanf(" %c", &operation) != 1) {
        printf("Invalid operator.\n");
        return 1;
    }

    printf("Enter second number: ");
    if (scanf("%lf", &secondNumber) != 1) {
        printf("Invalid number.\n");
        return 1;
    }

    switch (operation) {
        case '+':
            result = firstNumber + secondNumber;
            printf("%.2f + %.2f = %.2f\n", firstNumber, secondNumber, result);
            break;
        case '-':
            result = firstNumber - secondNumber;
            printf("%.2f - %.2f = %.2f\n", firstNumber, secondNumber, result);
            break;
        case '*':
            result = firstNumber * secondNumber;
            printf("%.2f * %.2f = %.2f\n", firstNumber, secondNumber, result);
            break;
        case '/':
            if (secondNumber == 0) {
                printf("Cannot divide by zero.\n");
                return 1;
            }
            result = firstNumber / secondNumber;
            printf("%.2f / %.2f = %.2f\n", firstNumber, secondNumber, result);
            break;
        default:
            printf("Unsupported operator. Use +, -, *, or /.\n");
            return 1;
    }

    return 0;
}
