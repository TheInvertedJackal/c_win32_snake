    // 100% vibe coding B] (End me)
    
    #include <windows.h>
    #include <stdio.h>

    const char numShift[] = ")!@#$%^&*(";

    int process_win_key(WPARAM wParam, int shift_mod){
        if (wParam >= 'A' && wParam <= 'Z'){
            if(shift_mod == 0){
                wParam = wParam + 32;
            }
            printf("%c", wParam);
        }
        if (wParam == VK_RETURN) printf("\n");
        if (wParam == VK_SPACE) printf(" ");
        if (wParam >= '0' && wParam <= '9'){
            // We are not shifted
            if(shift_mod == 0){
                printf("%c", wParam);
            } else { // We are shifted
                printf("%c", numShift[wParam - '0']);
            }
        }
        if (wParam == VK_BACK){
            printf("\b \b");
        }
        return 0;
    }

    // In a better world, this wouldn't be global!!!
    int shift_mod = 0;

    // Window procedure function
    LRESULT CALLBACK SnakeWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
            case WM_DESTROY:
                PostQuitMessage(0);
                return 0;
            case WM_PAINT: {
                PAINTSTRUCT ps;
                HDC hdc = BeginPaint(hwnd, &ps);
                TextOut(hdc, 100, 200, "Hello, World!", 13); // Draw "Hello, World!"
                EndPaint(hwnd, &ps);
                return 0;
            case WM_KEYDOWN:
                process_win_key(wParam, shift_mod);
                if(wParam == VK_SHIFT) shift_mod = 1;
                return 0;
            case WM_KEYUP:
                if(wParam == VK_SHIFT) shift_mod = 0;
                return 0;
            }
        }
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

    LRESULT CALLBACK WindowProcChild(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
            case WM_DESTROY:
                PostQuitMessage(0);
                return 0;
            case WM_PAINT: {
                PAINTSTRUCT ps;
                HDC hdc = BeginPaint(hwnd, &ps);
                TextOut(hdc, 100, 200, "Hola from Child!", 17);
                EndPaint(hwnd, &ps);
                return 0;
            }
        }
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

    // Entry point of the application
    int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
        const char CLASS_NAME[] = "MyWindowClass";
        const char CHILD_NAME[] = "ChildWindowClass";

        WNDCLASS wc = {};
        wc.lpfnWndProc = SnakeWindowProc;
        wc.hInstance = hInstance;
        wc.lpszClassName = CLASS_NAME;
        wc.hIcon = (HICON)LoadImage(NULL, "erm.ico", 
                            IMAGE_ICON, 0, 0, 
                            LR_LOADFROMFILE | LR_DEFAULTSIZE);

        WNDCLASS wc_child = {};
        wc_child.lpfnWndProc = WindowProcChild;
        wc_child.hInstance = hInstance;
        wc_child.lpszClassName = CHILD_NAME;

        RegisterClass(&wc);
        printf("Parent registered!\n");
        HWND hwnd = CreateWindowEx(
            0,                              // Optional window styles.
            CLASS_NAME,                     // Window class
            "Window Window",              // Window text
            WS_OVERLAPPEDWINDOW,            // Window style

            // Size and position (start x, start y, size x [width], size y [height])
            CW_USEDEFAULT, CW_USEDEFAULT, 300, 400,

            NULL,       // Parent window
            NULL,       // Menu
            hInstance,  // Instance handle
            NULL        // Additional application data
        );

        if (hwnd == NULL) {
            return 0;
        }

        printf("Parent created!\n");

        // RegisterClass(&wc_child);
        // printf("Child registered!\n");

        // HWND hwnd_child = CreateWindowEx(
        //     0,                              // Optional window styles.
        //     CHILD_NAME,                     // Window class
        //     "Window Child",              // Window text
        //     WS_CHILD | WS_VISIBLE | WS_BORDER,            // Window style

        //     // Size and position (start x, start y, size x [width], size y [height])
        //     CW_USEDEFAULT, CW_USEDEFAULT, 300, 400,

        //     hwnd,       // Parent window
        //     NULL,       // Menu
        //     hInstance,  // Instance handle
        //     NULL        // Additional application data
        // );

        // // Failed to create window
        // if (hwnd_child == NULL) {
        //     return 0;
        // }

        //printf("Child Created!\n");

        ShowWindow(hwnd, nCmdShow);
        UpdateWindow(hwnd);
        // ShowWindow(hwnd_child, nCmdShow);
        // UpdateWindow(hwnd_child);

        // Run the message loop.
        MSG msg = {};
        while (GetMessage(&msg, NULL, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        return 0;
    }