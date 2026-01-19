windres resources.rc -o resources.o
::gcc -o test_gui.exe test.c -luser32 -lgdi32
:: When compileing, the -mwindows f
gcc -o game.exe resources.o snake.c -luser32 -lgdi32 -lwinmm -mwindows