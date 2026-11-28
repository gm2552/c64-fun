#include <stdio.h>
#include <c64/vic.h>
#include <c64/sprites.h>

// Multicolor balloon: 12x21 pixels, 2 bits each, with the Commodore logo.
//   . = 00 transparent
//   B = 01 shared multicolor 0 ($D025), blue
//   W = 10 sprite 0 color ($D027),      white
//   R = 11 shared multicolor 1 ($D026), red
// Aligned on a 64-byte VIC-II boundary below
static const byte balloon[64] = {
    0x00,0xaa,0x00, // ....WWWW....
    0x0a,0xaa,0xa0, // ..WWWWWWWW..
    0x2a,0x56,0xa8, // .WWWBBBWWWW.
    0x29,0x56,0xa8, // .WWBBBBWWWW.
    0xa5,0xa9,0x5a, // WWBBWWWBBBWW
    0xa5,0xa9,0x6a, // WWBBWWWBBWWW
    0xa5,0xaa,0xaa, // WWBBWWWWWWWW
    0xa5,0xab,0xea, // WWBBWWWRRWWW
    0xa5,0xab,0xfa, // WWBBWWWRRRWW
    0x29,0x56,0xa8, // .WWBBBBWWWW.
    0x2a,0x56,0xa8, // .WWWBBBWWWW.
    0x0a,0xaa,0xa0, // ..WWWWWWWW..
    0x02,0xaa,0x80, // ...WWWWWW...
    0x02,0x28,0x80, // ...W.WW.W...
    0x02,0x00,0x80, // ...W....W...
    0x00,0x82,0x00, // ....W..W....
    0x00,0x82,0x00, // ....W..W....
    0x00,0xff,0x00, // ....RRRR....
    0x00,0xff,0x00, // ....RRRR....
    0x00,0xff,0x00, // ....RRRR....
    0x00,0x00,0x00, // ............
    0 // 64th padding byte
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

    // The two colors shared by all multicolor sprites
    vic.spr_mcolor0 = VCOL_BLUE;
    vic.spr_mcolor1 = VCOL_RED;

    // Show sprite 0: visible, x=100, y=100, block, white,
    // multicolor=true, x_expand=true, y_expand=true
    spr_set(0, true, x, y, block, VCOL_WHITE, true, true, true);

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