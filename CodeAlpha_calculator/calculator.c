/*
 * ============================================================
 *  Project      : Basic Arithmetic Calculator
 *  Description  : Performs Addition, Subtraction, Multiplication,
 *                 and Division using switch-case for operation
 *                 selection. Includes input validation and
 *                 division-by-zero handling.
 *  Language     : C
 * ============================================================
 */

#include <stdio.h>

/* Function Prototypes */
void displayMenu(void);
int getOperatorChoice(void);
double getNumber(const char *prompt);
double calculate(double num1, double num2, int choice, int *isValid);
void displayResult(double num1, double num2, int choice, double result);

int main(void) {
    int choice, isValid;
    double num1, num2, result;
    char continueChoice;

    do {
        displayMenu();
        choice = getOperatorChoice();

        num1 = getNumber("Enter first number: ");
        num2 = getNumber("Enter second number: ");

        result = calculate(num1, num2, choice, &isValid);

        if (isValid) {
            displayResult(num1, num2, choice, result);
        }

        printf("\nDo you want to perform another calculation? (y/n): ");
        scanf(" %c", &continueChoice);
        printf("\n----------------------------------------\n");

    } while (continueChoice == 'y' || continueChoice == 'Y');

    printf("Thank you for using the calculator. Goodbye!\n");
    return 0;
}

/* Displays the operation menu */
void displayMenu(void) {
    printf("========== CALCULATOR MENU ==========\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("======================================\n");
}

/* Gets and validates the operator choice */
int getOperatorChoice(void) {
    int choice;
    printf("Enter your choice (1-4): ");
    scanf("%d", &choice);
    return choice;
}

/* Prompts and returns a numeric input */
double getNumber(const char *prompt) {
    double value;
    printf("%s", prompt);
    scanf("%lf", &value);
    return value;
}

/* Performs the calculation using switch-case */
double calculate(double num1, double num2, int choice, int *isValid) {
    double result = 0.0;
    *isValid = 1;

    switch (choice) {
        case 1:
            result = num1 + num2;
            break;

        case 2:
            result = num1 - num2;
            break;

        case 3:
            result = num1 * num2;
            break;

        case 4:
            if (num2 == 0) {
                printf("\nError: Division by zero is not allowed.\n");
                *isValid = 0;
            } else {
                result = num1 / num2;
            }
            break;

        default:
            printf("\nError: Invalid choice. Please select between 1-4.\n");
            *isValid = 0;
    }

    return result;
}

/* Displays the final result in a formatted manner */
void displayResult(double num1, double num2, int choice, double result) {
    const char *operators[] = {"+", "-", "*", "/"};
    printf("\nResult: %.2lf %s %.2lf = %.2lf\n",
           num1, operators[choice - 1], num2, result);
}