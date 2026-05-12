#include <windows.h>
#include <commctrl.h>
#include <stdio.h>

// Link to the Zig function
extern void calculateFibonacci(int n, char* buffer);

// Global UI Handles
HWND hInput, hOutput, hGenerate, hClear, hToggle, hProgress, hPercentText, hLabel, hTimerText;
BOOL isDarkMode = FALSE;
char resultBuffer[500000]; // Shared memory for Fibonacci result

void ApplyTheme(HWND hwnd) {
    InvalidateRect(hwnd, NULL, TRUE);
    UpdateWindow(hwnd);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            // Row 1: Input and Timer Label
            hLabel = CreateWindow("STATIC", "Enter the number:", WS_VISIBLE | WS_CHILD, 10, 15, 130, 20, hwnd, NULL, NULL, NULL);
            hInput = CreateWindow("EDIT", "100", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 145, 10, 100, 30, hwnd, NULL, NULL, NULL);
            hTimerText = CreateWindow("STATIC", "Time Taken: 0.000s", WS_VISIBLE | WS_CHILD | SS_RIGHT, 250, 15, 150, 20, hwnd, NULL, NULL, NULL);

            // Row 2: Buttons
            hGenerate = CreateWindow("BUTTON", "", WS_VISIBLE | WS_CHILD, 10, 50, 120, 35, hwnd, (HMENU)1, NULL, NULL);
            hClear = CreateWindow("BUTTON", "", WS_VISIBLE | WS_CHILD, 140, 50, 100, 35, hwnd, (HMENU)2, NULL, NULL);
            hToggle = CreateWindow("BUTTON", "", WS_VISIBLE | WS_CHILD, 250, 50, 110, 35, hwnd, (HMENU)3, NULL, NULL);

            // Set Icons using Wide-Character Hex Literals for compiler compatibility
            SetWindowTextW(hGenerate, L"\x2699 Generate"); // Gear Symbol
            SetWindowTextW(hClear, L"\xD83D\xDDD1 Clear");   // Trash Can Symbol
            SetWindowTextW(hToggle, L"\x25D1 Theme");    // Circle/Mode Symbol

            // Main Output Area
            hOutput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL | ES_READONLY, 
                                    10, 100, 365, 230, hwnd, NULL, NULL, NULL);
            
            // Progress Bar and Percent Label
            hProgress = CreateWindowEx(0, PROGRESS_CLASS, NULL, WS_CHILD | WS_VISIBLE | PBS_SMOOTH, 10, 340, 365, 25, hwnd, NULL, NULL, NULL);
            hPercentText = CreateWindow("STATIC", "0%", WS_VISIBLE | WS_CHILD | SS_CENTER, 150, 345, 80, 16, hwnd, NULL, NULL, NULL);
            
            // Fonts
            HFONT hFont = CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Consolas");
            HFONT hIconFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI Symbol");
            
            SendMessage(hOutput, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessage(hInput, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessage(hGenerate, WM_SETFONT, (WPARAM)hIconFont, TRUE);
            SendMessage(hClear, WM_SETFONT, (WPARAM)hIconFont, TRUE);
            SendMessage(hToggle, WM_SETFONT, (WPARAM)hIconFont, TRUE);
            break;
        }

        case WM_SIZE: {
            int width = LOWORD(lParam);
            int height = HIWORD(lParam);
            // Fully dynamic layout for Maximizing
            MoveWindow(hOutput, 10, 100, width - 20, height - 180, TRUE);
            MoveWindow(hProgress, 10, height - 40, width - 20, 25, TRUE);
            MoveWindow(hPercentText, (width / 2) - 40, height - 35, 80, 16, TRUE);
            MoveWindow(hTimerText, width - 170, 15, 150, 20, TRUE);
            break;
        }

        case WM_COMMAND: {
            if (LOWORD(wParam) == 1) { // Generate Action
                char inVal[32], timeOut[64];
                GetWindowText(hInput, inVal, 32);
                int n = atoi(inVal);

                // UI feedback before calculation
                SetWindowText(hPercentText, "Working...");
                SendMessage(hProgress, PBM_SETPOS, 10, 0);
                UpdateWindow(hPercentText);
                UpdateWindow(hProgress);

                // High-resolution timer
                LARGE_INTEGER frequency, start, end;
                QueryPerformanceFrequency(&frequency);
                QueryPerformanceCounter(&start);

                calculateFibonacci(n, resultBuffer);
                
                QueryPerformanceCounter(&end);
                double elapsed = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
                
                // Display Results
                sprintf(timeOut, "Time Taken: %.4fs", elapsed);
                SetWindowText(hTimerText, timeOut);
                SetWindowText(hOutput, resultBuffer);
                SendMessage(hProgress, PBM_SETPOS, 100, 0);
                SetWindowText(hPercentText, "100%");
            }
            if (LOWORD(wParam) == 2) { // Clear Action
                SetWindowText(hOutput, "");
                SetWindowText(hTimerText, "Time Taken: 0.000s");
                SendMessage(hProgress, PBM_SETPOS, 0, 0);
                SetWindowText(hPercentText, "0%");
            }
            if (LOWORD(wParam) == 3) { // Theme Toggle
                isDarkMode = !isDarkMode;
                ApplyTheme(hwnd);
            }
            break;
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            if (lParam == (LPARAM)hPercentText) {
                SetBkMode(hdc, TRANSPARENT);
                return (LRESULT)GetStockObject(NULL_BRUSH);
            }
            if (isDarkMode) {
                SetTextColor(hdc, RGB(0, 255, 255));
                SetBkColor(hdc, RGB(30, 30, 30));
                return (LRESULT)CreateSolidBrush(RGB(30, 30, 30));
            }
            break;
        }

        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            if (isDarkMode) {
                SetTextColor(hdc, RGB(0, 255, 255));
                SetBkColor(hdc, RGB(30, 30, 30));
                return (LRESULT)CreateSolidBrush(RGB(30, 30, 30));
            }
            break;
        }

        case WM_DESTROY: PostQuitMessage(0); break;
        default: return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "FibClass";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClass(&wc);

    HWND hwnd = CreateWindow("FibClass", "Fibonacci Calculator", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 450, 450, NULL, NULL, hInstance, NULL);
    
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}