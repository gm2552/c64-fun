//
// BASIC wedge adding the HELLO command
//
// To change what HELLO does, edit hello_command(). It's ordinary C.
//
// The whole program stays where it was loaded. To protect it, the installer
// moves the start of BASIC memory up to BASIC_START.
//

#include <stdio.h>

// Everything (code, data, heap and C stack) must fit below this address.
// If the program outgrows it, the build fails; raise it (here only).
#define BASIC_START 0x3000

#pragma stacksize(0x0400)
#pragma heapsize(0x0400)
#pragma region(main, 0x0880, BASIC_START, , , {code, data, bss, heap, stack})

//
// The command
//

void hello_command(void) {
    printf("HELLO C64 WORLD!\n");
}

//
// Wedge plumbing
//

// BASIC "execute next statement" vector
#define IGONE (*(void* volatile*) 0x0308)

// Original vector, for statements that aren't ours. Defaults to BASIC's own.
__export void* old_igone = (void*) 0xa7e4;

// C stack pointer, captured by the installer
__export unsigned c_stack;

__export char saved_txtptr[2];

// C and BASIC both use zero page $02-$8F, so BASIC's copy is saved here while
// C code runs.
__export char basic_zeropage[0x8e];

// BASIC enters here before each statement. This must be assembly: it's reached
// by a jump rather than a call, and it can't use C until zero page is saved.
__asm wedge {
    lda $7a             // remember TXTPTR
    sta saved_txtptr
    lda $7b
    sta saved_txtptr + 1

    jsr $0073           // CHRGET: first character of the statement
    cmp #$48            // 'H'
    bne pass

    ldy #1              // HELLO has no BASIC keywords in it, so it is
    lda ($7a), y        // not tokenized and can be compared as plain text
    cmp #$45            // 'E'
    bne pass
    iny
    lda ($7a), y
    cmp #$4c            // 'L'
    bne pass
    iny
    lda ($7a), y
    cmp #$4c            // 'L'
    bne pass
    iny
    lda ($7a), y
    cmp #$4f            // 'O'
    bne pass

    clc                 // move TXTPTR to the 'O'
    lda $7a
    adc #4
    sta $7a
    bcc save
    inc $7b

save:
    ldx #0
saveloop:
    lda $02, x
    sta basic_zeropage, x
    inx
    cpx #$8e
    bne saveloop

    lda c_stack         // $23/$24 is Oscar64's stack pointer
    sta $23
    lda c_stack + 1
    sta $24

    jsr hello_command

    ldx #0
restore:
    lda basic_zeropage, x
    sta $02, x
    inx
    cpx #$8e
    bne restore

    jsr $0073           // step past the command
    jmp $a7ae           // BASIC main loop (errors if junk follows)

pass:
    lda saved_txtptr    // not HELLO: restore TXTPTR and let BASIC handle it
    sta $7a
    lda saved_txtptr + 1
    sta $7b
    jmp (old_igone)
}

int main() {
    void* handler = (void*) wedge;

    // Installing twice would chain the wedge to itself and hang BASIC
    if (IGONE != handler) {
        c_stack = *(volatile unsigned*) 0x23;

        // Create an empty BASIC program at the new start of BASIC memory
        volatile char* basic = (volatile char*) BASIC_START;
        basic[0] = 0;
        basic[1] = 0;
        basic[2] = 0;
        *(volatile unsigned*) 0x2b = BASIC_START + 1;   // start of program
        *(volatile unsigned*) 0x2d = BASIC_START + 3;   // start of variables
        *(volatile unsigned*) 0x2f = BASIC_START + 3;   // start of arrays
        *(volatile unsigned*) 0x31 = BASIC_START + 3;   // end of arrays

        old_igone = IGONE;
        IGONE = handler;
    }

    printf("HELLO COMMAND INSTALLED.\n");

    return 0;
}
