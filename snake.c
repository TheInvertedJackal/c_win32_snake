// Attempting to Learn Win32 a bit!

#include <windows.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mmsystem.h>
#include "resource.h"
enum SNAKE_DIR{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

enum GAME_STATE{
    ALIVE,
    DEAD
};

enum SNAKE_DIR curr_dir = RIGHT;
enum GAME_STATE curr_state = ALIVE;

const int food_value = -1;

const int game_height = 15;
const int game_width = 20;
int *game_board = 0;
//int game_board[game_height * game_width];
int snake_size = 1;
int win_size = 30;
int curr_x = 4;
int curr_y = 4;

// Game Logic

int get_random_int(int min, int max){
    int value = (rand() % (max - min + 1)) + min;
    return value;
}

int get_game_index(int x, int y){
    if(x < 0 || x >= game_width) return -1;
    if(y < 0 || y >= game_height) return -1;
    return game_width * y + x;
}

int place_food(){
    while(1){
        int x = get_random_int(0, game_width - 1);
        int y = get_random_int(0, game_height - 1);
        int food_index = get_game_index(x, y);
        // If index is 'empty'
        if(game_board[food_index] == 0){
            game_board[food_index] = food_value;
            //printf("Food at %d, %d\n", x, y);
            return food_index;
        }
    }
}

int attempt_move(){
    int new_index = 0;
    switch (curr_dir)
    {
    case UP:
        curr_y -= 1;
        break;
    case DOWN:
        curr_y += 1;
        break;
    case LEFT:
        curr_x -= 1;
        break;
    case RIGHT:
        curr_x += 1;
        break;
    default:
        break;
    }
    return get_game_index(curr_x, curr_y);
}

int game_start(){
    // Set SRAND
    srand(time(NULL));
    snake_size = 1;
    // Init board if not already
    if(game_board == 0){
        game_board = (int *)malloc(game_height * game_width * sizeof(int));
    }
    // Reset board
    for (int i = 0; i < game_height * game_width; i++){
        game_board[i] = 0;
    }
    
    // Place Snake
    curr_x = get_random_int(2, game_width - 3);
    curr_y = get_random_int(2, game_height - 3);
    int snake_index = get_game_index(curr_x, curr_y);
    //printf("Snake at %d, %d\n", curr_x, curr_y);
    if(snake_index == -1) return -1;
    game_board[snake_index] = snake_size;
    curr_state = ALIVE;
    // Place first random food
    place_food();
}

int update_board(){
    for (int i = 0; i < game_width * game_height; i++){
        if(game_board[i] > 0){
            game_board[i] -= 1;
        }
    }
    return 0;
}

int update_food(){
    for (int i = 0; i < game_width * game_height; i++){
        if(game_board[i] > 0){
            game_board[i] += 1;
        }
    }
    return 0;
}

int update_tick(){
    // Cannot run when dead
    if(curr_state != ALIVE) {
        return -1;
    }
    if(snake_size >= win_size) return 1;
    // Attempt to move snake in chosen direction
    int to_index = attempt_move();
    // If failed, set the game to the failed state
    if (to_index == -1){
        curr_state = DEAD;
        PlaySound(TEXT("sfx\\explode.wav"), NULL, SND_FILENAME | SND_ASYNC);
        return -1;
    }
    // Else continue game
    // Go though whole board, decrement any numbers that are more than 0
    update_board();
    // Read value of the index to go to
    int tile_status = game_board[to_index];
    // If number is greater than 0, fail
    if (tile_status > 0){
        curr_state = DEAD;
        PlaySound(TEXT("sfx\\sigh.wav"), NULL, SND_FILENAME | SND_ASYNC);
        return -1;
    }
    // If number is -1, add one to snake heath
    if (tile_status == food_value){
        snake_size += 1;
        // Update snake tiles to last 1 longer
        if(snake_size >= win_size) {  // You won!
            PlaySound(TEXT("sfx\\extraball.wav"), NULL, SND_FILENAME | SND_ASYNC);
            return 1;
        }
        if (rand() % 2){
            PlaySound(TEXT("sfx\\peghit_low.wav"), NULL, SND_FILENAME | SND_ASYNC);
        } else {
            PlaySound(TEXT("sfx\\peghit.wav"), NULL, SND_FILENAME | SND_ASYNC);

        }
        update_food();
        // Place new food!
        place_food();
    }
    // Set index to snake_size
    game_board[to_index] = snake_size;
    return 0;
}

// Window Update ----------- ============== -------------- ================= ----------------

int tile_size_px = 50;
int window_width = 0;
int window_height = 0;

enum WINDOW_STATE {
    GAME,
    RESET,
    WON,
    INTRO
};

enum WINDOW_STATE win_state = INTRO;

int process_key(WPARAM wParam){
    if (win_state == INTRO){
        win_state = GAME;
        return 0;
    }
    if (wParam == 'R'){
        game_start();
        win_state = GAME;
    }
    switch (wParam)
    {
    case VK_UP:
    case 'W':
        curr_dir = UP;
        break;
    case VK_DOWN:
    case 'S':
        curr_dir = DOWN;
        break;
    case VK_LEFT:
    case 'A':
        curr_dir = LEFT;
        break;
    case VK_RIGHT:
    case 'D':
        curr_dir = RIGHT;
        break;
    }
    if (wParam == 'E'){
        // TODO UPDATE TO BE BASED ON TIME!

    }
    return 0;
}

int paint_background(HDC hdc, int r, int g, int b){
    // Paint background
    HBRUSH hBrush = CreateSolidBrush(RGB(r,g,b));
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    Rectangle(hdc, 0, 0, window_width, window_height);

    SelectObject(hdc, hOldBrush);
    DeleteObject(hBrush);
}

int paint_snake(HDC hdc){
    HBRUSH hBrush = CreateSolidBrush(RGB(50,255,50));
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    for (int x = 0; x < game_width; x++){
        for (int y = 0; y < game_height; y++){
            int index = get_game_index(x, y);
            if(game_board[index] > 0){
                int upper_left_x = x * tile_size_px;
                int upper_left_y = y * tile_size_px;
                Rectangle(hdc, upper_left_x, upper_left_y, upper_left_x + tile_size_px, upper_left_y + tile_size_px);
            }
        }
    }

    SelectObject(hdc, hOldBrush);
    DeleteObject(hBrush);
}

int paint_food(HDC hdc){
    HBRUSH hBrush = CreateSolidBrush(RGB(255,0,0));
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    for (int x = 0; x < game_width; x++){
        for (int y = 0; y < game_height; y++){
            int index = get_game_index(x, y);
            if(game_board[index] == food_value){
                int upper_left_x = x * tile_size_px;
                int upper_left_y = y * tile_size_px;
                Rectangle(hdc, upper_left_x, upper_left_y, upper_left_x + tile_size_px, upper_left_y + tile_size_px);
            }
        }
    }
    
    SelectObject(hdc, hOldBrush);
    DeleteObject(hBrush);
}

int paint_background_w_text(HDC hdc, int r, int g, int b, const char* text, int size){
    // Paint background
    paint_background(hdc, r, g, b);
    SetBkMode(hdc, TRANSPARENT);
    TextOut(hdc, 10, 10, text, size);
}

int paint_game(HDC hdc){
    switch (win_state)
    {
    case GAME:
            paint_background(hdc,0,0,0);
            paint_food(hdc);
            paint_snake(hdc);
        break;
    case RESET:
        paint_background_w_text(hdc, 255, 150, 150, "Press \'R\' to restart.", 22);
        break;
    case WON:
        paint_background_w_text(hdc, 150, 255, 150, "You won! Press \'R\' to restart.", 31);
        break;
    case INTRO:
        paint_background_w_text(hdc, 150, 150, 150, "Welcome to Snake! Controls are WASD or Arrow Keys. Press any Key to Play!", 74);
        break;
    default:
        break;
    }
    
}

LRESULT CALLBACK SnakeWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_DESTROY: {
            PostQuitMessage(0);
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            //TextOut(hdc, 100, 200, "Hello, World!", 13); // Draw "Hello, World!"
            //paint_loose(hdc);
            paint_game(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_KEYDOWN: {
            process_key(wParam);
            InvalidateRect(hwnd, NULL, TRUE);
            UpdateWindow(hwnd);
            return 0;
        }
        case WM_TIMER: {
            if(win_state == GAME){
                int game_status = update_tick();  
                if(game_status == -1) win_state = RESET;
                if(game_status == 1) win_state = WON;
                InvalidateRect(hwnd, NULL, TRUE);
                UpdateWindow(hwnd);
            }
            return 0;
        }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    window_width = tile_size_px * game_width;
    window_height = tile_size_px * game_height;
    const char CLASS_NAME[] = "SnakeGame";
    WNDCLASS snake_window_class = {};
    snake_window_class.lpfnWndProc = SnakeWindowProc;
    snake_window_class.hInstance = hInstance;
    snake_window_class.lpszClassName = CLASS_NAME;
    snake_window_class.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1));

    RegisterClass(&snake_window_class);
    DWORD window_style = WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME;
    RECT rect = {0, 0, window_width, window_height};

    AdjustWindowRect(&rect,window_style, FALSE);

    int actual_width = rect.right - rect.left;
    int actual_height = rect.bottom - rect.top;

    HWND hwnd = CreateWindowEx(
        0,                              // Optional window styles.
        CLASS_NAME,                     // Window class
        "Snake",              // Window text
        window_style,            // Window style
        // Size and position (start x, start y, size x [width], size y [height])
        CW_USEDEFAULT, CW_USEDEFAULT, actual_width, actual_height,
        NULL,       // Parent window
        NULL,       // Menu
        hInstance,  // Instance handle
        NULL        // Additional application data
    );

    if (hwnd == NULL) {
        return 0;
    }

    game_start();

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    SetTimer(hwnd, 0x777, 150, NULL);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    KillTimer(hwnd, 0x777);
    return 0;
}