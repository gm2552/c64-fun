#include <stdio.h>
#include <c64/vic.h>
#include <c64/sprites.h>

// Align the 64-byte balloon sprite directly on a 64-byte VIC-II boundary
static const byte balloon[64] = {
    0,127,0,   1,255,192, 3,255,224, 3,231,224,
    7,217,240, 7,223,240, 7,217,240, 3,231,224,
    3,255,224, 3,255,224, 2,255,160, 1,127,64,
    1,62,64,   0,156,128, 0,156,128, 0,73,0,
    0,73,0,    0,62,0,    0,62,0,    0,62,0,
    0,28,0,    0 // 64th padding byte
};
#pragma align(balloon, 64)


int main(void)
{
    // Clear screen (PETSCII 147)
    putchar(147);

    // Initialize sprite library using default screen RAM at 0x0400
    spr_init((char *)0x0400);

    // Calculate the VIC-II 64-byte block number from the aligned pointer
    byte block = (unsigned)balloon >> 6;

    // Starting position and velocity
    int x = 100;
    int y = 100;
    int dx = 2;
    int dy = 2;

    // Show sprite 0: visible, x=100, y=100, block, cyan,
    // multicolor=false, x_expand=true, y_expand=true
    spr_set(0, true, x, y, block, VCOL_CYAN, false, true, true);

    for (;;)
    {
        // Sync to bottom of screen (1 iteration per frame, 50/60 fps)
        vic_waitBottom();
        vic_waitTop();

        x += dx;
        y += dy;

        if (x <= 24 || x >= 296)
            dx = -dx;

        if (y <= 50 || y >= 208)
            dy = -dy;

        // Updates X (including the 9th bit in $D010) and Y in one call
        spr_move(0, x, y);
    }

    return 0;
}