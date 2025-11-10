CFLAGS="-I./vendor/microui \
        -I./vendor/SDL2/include \
        -I./vendor/SDL2_ttf/include \
        -Wall -std=c11 -pedantic -O3 -g"

LIBS="-L./vendor/SDL2/lib -L./vendor/SDL2_ttf/lib \
      -lSDL2 -lSDL2_ttf \
      -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm"

gcc main.c ui.c process.c renderer.c ./vendor/microui/microui.c $CFLAGS $LIBS -o taskmgr
