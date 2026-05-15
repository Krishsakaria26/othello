#include <windows.h>
#include <windowsx.h>
#include <stdio.h>
#include "board.h"
#include "moves.h"
#include "game.h"

#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 700
#define CELL_SIZE 60
#define BOARD_OFFSET_X 30
#define BOARD_OFFSET_Y 80

HWND ghwnd;
HDC ghdc;
HBRUSH hBrushGreen, hBrushBlack, hBrushWhite, hBrushGray;
HPEN hPenBlack;
char currentPlayer = 'B';
int gameOver = 0;
int bScore = 0, wScore = 0;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

void drawBoard(HDC hdc) {
    // Draw green background
    RECT rect = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
    FillRect(hdc, &rect, hBrushGreen);

    // Draw title
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));
    HFONT hFont = CreateFont(24, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, "Arial");
    HFONT oldFont = SelectObject(hdc, hFont);
    TextOut(hdc, 150, 10, "OTHELLO GAME", 12);

    // Draw score
    hFont = CreateFont(16, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, "Arial");
    SelectObject(hdc, hFont);
    char scoreText[50];
    sprintf(scoreText, "Black: %d | White: %d | Current: %c", bScore, wScore, currentPlayer);
    TextOut(hdc, 50, 50, scoreText, strlen(scoreText));

    SelectObject(hdc, oldFont);
    DeleteObject(hFont);

    // Draw board grid
    for (int i = 0; i <= SIZE; i++) {
        int x1 = BOARD_OFFSET_X;
        int y1 = BOARD_OFFSET_Y + i * CELL_SIZE;
        int x2 = BOARD_OFFSET_X + SIZE * CELL_SIZE;
        int y2 = BOARD_OFFSET_Y + i * CELL_SIZE;
        MoveToEx(hdc, x1, y1, NULL);
        LineTo(hdc, x2, y2);

        x1 = BOARD_OFFSET_X + i * CELL_SIZE;
        y1 = BOARD_OFFSET_Y;
        x2 = BOARD_OFFSET_X + i * CELL_SIZE;
        y2 = BOARD_OFFSET_Y + SIZE * CELL_SIZE;
        MoveToEx(hdc, x1, y1, NULL);
        LineTo(hdc, x2, y2);
    }

    // Draw pieces
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int x = BOARD_OFFSET_X + j * CELL_SIZE + CELL_SIZE / 2;
            int y = BOARD_OFFSET_Y + i * CELL_SIZE + CELL_SIZE / 2;
            int radius = CELL_SIZE / 2 - 5;

            if (board[i][j] == 'B') {
                SelectObject(hdc, hBrushBlack);
                Ellipse(hdc, x - radius, y - radius, x + radius, y + radius);
            } else if (board[i][j] == 'W') {
                SelectObject(hdc, hBrushWhite);
                Ellipse(hdc, x - radius, y - radius, x + radius, y + radius);
                SelectObject(hdc, hPenBlack);
            } else if (hasValidMove(currentPlayer)) {
                // Show possible moves
                if (isValidMove(i, j, currentPlayer)) {
                    SelectObject(hdc, hBrushGray);
                    Ellipse(hdc, x - 3, y - 3, x + 3, y + 3);
                }
            }
        }
    }

    // Draw game over message
    if (gameOver) {
        SetBkMode(hdc, OPAQUE);
        SetBkColor(hdc, RGB(0, 0, 0));
        SetTextColor(hdc, RGB(255, 255, 0));
        hFont = CreateFont(20, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, "Arial");
        SelectObject(hdc, hFont);
        char resultText[100];
        if (bScore > wScore) {
            sprintf(resultText, "PLAYER 1 (BLACK) WON! %d-%d", bScore, wScore);
        } else if (wScore > bScore) {
            sprintf(resultText, "PLAYER 2 (WHITE) WON! %d-%d", wScore, bScore);
        } else {
            sprintf(resultText, "DRAW! %d-%d", bScore, wScore);
        }
        TextOut(hdc, 80, 620, resultText, strlen(resultText));
        DeleteObject(hFont);
    }
}

void updateScore() {
    bScore = 0;
    wScore = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 'B') bScore++;
            else if (board[i][j] == 'W') wScore++;
        }
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            drawBoard(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            if (gameOver) {
                initBoard();
                gameOver = 0;
                currentPlayer = 'B';
            } else if (!hasValidMove(currentPlayer)) {
                if (!hasValidMove(opponent(currentPlayer))) {
                    gameOver = 1;
                    updateScore();
                } else {
                    currentPlayer = opponent(currentPlayer);
                }
            } else {
                int x = GET_X_LPARAM(lParam);
                int y = GET_Y_LPARAM(lParam);
                int col = (x - BOARD_OFFSET_X) / CELL_SIZE;
                int row = (y - BOARD_OFFSET_Y) / CELL_SIZE;

                if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
                    if (isValidMove(row, col, currentPlayer)) {
                        makeMove(row, col, currentPlayer);
                        updateScore();
                        currentPlayer = opponent(currentPlayer);

                        // Check if game is over
                        if (!hasValidMove('B') && !hasValidMove('W')) {
                            gameOver = 1;
                        } else if (!hasValidMove(currentPlayer)) {
                            if (!hasValidMove(opponent(currentPlayer))) {
                                gameOver = 1;
                            } else {
                                currentPlayer = opponent(currentPlayer);
                            }
                        }
                    }
                }
            }
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void runGUI() {
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "OthelloGame";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClass(&wc);

    ghwnd = CreateWindow(
        "OthelloGame",
        "Othello Game",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        NULL, NULL, wc.hInstance, NULL
    );

    if (!ghwnd) return;

    // Create brushes and pens
    hBrushGreen = CreateSolidBrush(RGB(34, 139, 34));
    hBrushBlack = CreateSolidBrush(RGB(0, 0, 0));
    hBrushWhite = CreateSolidBrush(RGB(255, 255, 255));
    hBrushGray = CreateSolidBrush(RGB(150, 150, 150));
    hPenBlack = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));

    ShowWindow(ghwnd, SW_SHOW);
    UpdateWindow(ghwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // Cleanup
    DeleteObject(hBrushGreen);
    DeleteObject(hBrushBlack);
    DeleteObject(hBrushWhite);
    DeleteObject(hBrushGray);
    DeleteObject(hPenBlack);
}
