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

        // Поле ввода первого числа (ValueBox позволяет вводить целые числа)
        if (GuiValueBox((Rectangle){ 50, 50, 100, 30 }, "A:", &num1, -999, 999, editA)) {
            editA = !editA;      // клик по боксу переключает режим
            if (editA) editB = false;  // если редактируем A, выключаем B
        }


        // Кнопки выбора операции
        if (GuiButton((Rectangle){ 160, 50, 40, 30 }, "+")) operation = '+';
        if (GuiButton((Rectangle){ 210, 50, 40, 30 }, "-")) operation = '-';
        if (GuiButton((Rectangle){ 260, 50, 40, 30 }, "*")) operation = '*';
        if (GuiButton((Rectangle){ 310, 50, 40, 30 }, "/")) operation = '/';

        // Поле ввода второго числа
        // B
        if (GuiValueBox((Rectangle){ 50, 100, 100, 30 }, "B:", &num2, -999, 999, editB)) {
            editB = !editB;
            if (editB) editA = false;
        }

        // Кнопка "Вычислить"
        if (GuiButton((Rectangle){ 170, 150, 100, 30 }, "=")) {
            calculatePressed = true;
        }

        // Отображение результата (если есть)
        if (resultText[0] != '\0') {
            DrawText(resultText, 50, 200, 20, BLACK);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}