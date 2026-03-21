#include <stdio.h>
#include <stdbool.h>
#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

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
    const int screenWidth = 400;
    const int screenHeight = 300;
    bool editA = false;
    bool editB = false;

    InitWindow(screenWidth, screenHeight, "Calculator C raygui");
    SetTargetFPS(60);  // плавная отрисовка

    // Переменные для хранения введённых чисел и операции
    int num1 = 0, num2 = 0, result = 0;
    char operation = '+';
    char resultText[64] = "";  // для вывода результата

    // Флаг для обработки нажатия "="
    bool calculatePressed = false;

    while (!WindowShouldClose()) {
        // --- Обработка ввода и вычисления ---
        if (calculatePressed) {
            result = mathOperation(num1, num2, operation);
            snprintf(resultText, sizeof(resultText), "Result: %d", result);
            calculatePressed = false;
        }

        // --- Рисование ---
        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

        /* Макет: один ряд — компактные A и B рядом, ниже операторы и "=".
         * Координаты — Rectangle { x, y, ширина, высота }. */
        const int pad = 20;
        const int rowH = 26;       /* ниже, чем раньше */
        const int inputY = 14;
        const int inputGap = 10;   /* зазор между A и B */
        const int inputW = (screenWidth - 2 * pad - inputGap) / 2;

        if (GuiValueBox((Rectangle){ pad, inputY, inputW, rowH }, "A:", &num1, -999, 999, editA)) {
            editA = !editA;
            if (editA) editB = false;
        }

        if (GuiValueBox((Rectangle){ pad + inputW + inputGap, inputY, inputW, rowH }, "B:", &num2, -999,
                        999, editB)) {
            editB = !editB;
            if (editB) editA = false;
        }

        const int btnY = inputY + rowH + 10;
        const int btnW = 56; /* чуть уже, чтобы влезло 5 кнопок: + - * / C */
        const int btnGap = 8;
        const int opsRowW = 5 * btnW + 4 * btnGap;
        const int opsX0 = (screenWidth - opsRowW) / 2;

        if (GuiButton((Rectangle){ opsX0 + 0 * (btnW + btnGap), btnY, btnW, rowH }, "+"))
            operation = '+';
        if (GuiButton((Rectangle){ opsX0 + 1 * (btnW + btnGap), btnY, btnW, rowH }, "-"))
            operation = '-';
        if (GuiButton((Rectangle){ opsX0 + 2 * (btnW + btnGap), btnY, btnW, rowH }, "*"))
            operation = '*';
        if (GuiButton((Rectangle){ opsX0 + 3 * (btnW + btnGap), btnY, btnW, rowH }, "/"))
            operation = '/';
        /* C — не операция для mathOperation: просто убираем надпись с результатом */
        if (GuiButton((Rectangle){ opsX0 + 4 * (btnW + btnGap), btnY, btnW, rowH }, "C")) {
            result = 0;
            resultText[0] = '\0';
            num1 = 0;
            num2 = 0;
            operation = '+';
        }

        // Строка 4: "=" по центру
        const int eqW = 140;
        if (GuiButton((Rectangle){ (screenWidth - eqW) / 2, btnY + rowH + 12, eqW, rowH }, "=")) {
            calculatePressed = true;
        }

        if (resultText[0] != '\0') {
            DrawText(resultText, pad, btnY + rowH + 12 + rowH + 16, 20, BLACK);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}