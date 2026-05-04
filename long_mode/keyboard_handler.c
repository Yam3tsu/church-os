#include "keyboard_handler.h"
#include <io.h>

keyboard_scancode_t keyboard_scancode[] = {
    /* 0x00 */ 0,
    /* 0x01 */ ESC, /* ESC */
    /* 0x02 */ '1', /* 1 */
    /* 0x03 */ '2', /* 2 */
    /* 0x04 */ '3', /* 3 */
    /* 0x05 */ '4', /* 4 */
    /* 0x06 */ '5', /* 5 */
    /* 0x07 */ '6', /* 6 */
    /* 0x08 */ '7', /* 7 */
    /* 0x09 */ '8', /* 8 */
    /* 0x0A */ '9', /* 9 */
    /* 0x0B */ '0', /* 0 */
    /* 0x0C */ '-', /* - */
    /* 0x0D */ '=', /* = */
    /* 0x0E */ DEL, /* BKSP */
    /* 0x0F */ TAB, /* TAB */
    /* 0x10 */ 'q', /* Q */
    /* 0x11 */ 'w', /* W */
    /* 0x12 */ 'e', /* E */
    /* 0x13 */ 'r', /* R */
    /* 0x14 */ 't', /* T */
    /* 0x15 */ 'y', /* Y */
    /* 0x16 */ 'u', /* U */
    /* 0x17 */ 'i', /* I */
    /* 0x18 */ 'o', /* O */
    /* 0x19 */ 'p', /* P */
    /* 0x1A */ '[', /* [ */
    /* 0x1B */ ']', /* ] */
    /* 0x1C */ ENTER, /* ENTER */
    /* 0x1D */ L_CTRL, /* L CTRL */
    /* 0x1E */ 'a', /* A */
    /* 0x1F */ 's', /* S */
    /* 0x20 */ 'd', /* D */
    /* 0x21 */ 'f', /* F */
    /* 0x22 */ 'g', /* G */
    /* 0x23 */ 'h', /* H */
    /* 0x24 */ 'j', /* J */
    /* 0x25 */ 'k', /* K */
    /* 0x26 */ 'l', /* L */
    /* 0x27 */ ';', /* ; */
    /* 0x28 */ '\'', /* ' */
    /* 0x29 */ '`', /* ` */
    /* 0x2A */ L_SHIFT, /* L SHFT */
    /* 0x2B */ '\\', /* \ */
    /* 0x2C */ 'z', /* Z */
    /* 0x2D */ 'x', /* X */
    /* 0x2E */ 'c', /* C */
    /* 0x2F */ 'v', /* V */
    /* 0x30 */ 'b', /* B */
    /* 0x31 */ 'n', /* N */
    /* 0x32 */ 'm', /* M */
    /* 0x33 */ ',', /* , */
    /* 0x34 */ '.', /* . */
    /* 0x35 */ '/', /* / */
    /* 0x36 */ R_SHIFT, /* R SHFT */
    /* 0x37 */ KP_ASTERISK, /* KP * */
    /* 0x38 */ L_ALT, /* L ALT */
    /* 0x39 */ ' ', /* SPACE */
    /* 0x3A */ CAPS, /* CAPS */
    /* 0x3B */ F1,/* F1 */
    /* 0x3C */ F2,/* F2 */
    /* 0x3D */ F3,/* F3 */
    /* 0x3E */ F4,/* F4 */
    /* 0x3F */ F5,/* F5 */
    /* 0x40 */ F6,/* F6 */
    /* 0x41 */ F7,/* F7 */
    /* 0x42 */ F8,/* F8 */
    /* 0x43 */ F9,/* F9 */
    /* 0x44 */ F10, /* F10 */
    /* 0x45 */ NUM, /* NUM */
    /* 0x46 */ SCROLL, /* SCROLL */
    /* 0x47 */ KP_7, /* KP 7 */
    /* 0x48 */ KP_8, /* KP 8 */
    /* 0x49 */ KP_9, /* KP 9 */
    /* 0x4A */ KP_MINUS, /* KP - */
    /* 0x4B */ KP_4, /* KP 4 */
    /* 0x4C */ KP_5, /* KP 5 */
    /* 0x4D */ KP_6, /* KP 6 */
    /* 0x4E */ KP_PLUS, /* KP + */
    /* 0x4F */ KP_1, /* KP 1 */
    /* 0x50 */ KP_2, /* KP 2 */
    /* 0x51 */ KP_3, /* KP 3 */
    /* 0x52 */ KP_0, /* KP 0 */
    /* 0x53 */ KP_DOT, /* KP . */
    /* 0x54 */ 0,     
    /* 0x55 */ 0,     
    /* 0x56 */ 0,     
    /* 0x57 */ F11, /* F11 */
    /* 0x58 */ F12, /* F12 */
    /* 0x59 */ 0,     /* 0x5A */ 0,     /* 0x5B */ 0,     /* 0x5C */ 0,     /* 0x5D */ 0,     /* 0x5E */ 0,     /* 0x5F */ 0,     /* 0x60 */ 0,     /* 0x61 */ 0,     /* 0x62 */ 0,     /* 0x63 */ 0,     /* 0x64 */ 0,     /* 0x65 */ 0,     /* 0x66 */ 0,     /* 0x67 */ 0,     /* 0x68 */ 0,     /* 0x69 */ 0,     /* 0x6A */ 0,     /* 0x6B */ 0,     /* 0x6C */ 0,     /* 0x6D */ 0,     /* 0x6E */ 0,     /* 0x6F */ 0,     /* 0x70 */ 0,     /* 0x71 */ 0,     /* 0x72 */ 0,     /* 0x73 */ 0,     /* 0x74 */ 0,     /* 0x75 */ 0,     /* 0x76 */ 0,     /* 0x77 */ 0,     /* 0x78 */ 0,     /* 0x79 */ 0,     /* 0x7A */ 0,     /* 0x7B */ 0,     /* 0x7C */ 0,     /* 0x7D */ 0,     /* 0x7E */ 0,     /* 0x7F */ 0,     /* 0x80 */ 0, };

keyboard_extended_scancode_t keyboard_extended_scancode[] = {
    /* 0x00 */ 0,
    /* 0x01 */ 0,
    /* 0x02 */ 0,
    /* 0x03 */ 0,
    /* 0x04 */ 0,
    /* 0x05 */ 0,
    /* 0x06 */ 0,
    /* 0x07 */ 0,
    /* 0x08 */ 0,
    /* 0x09 */ 0,
    /* 0x0A */ 0,
    /* 0x0B */ 0,
    /* 0x0C */ 0,
    /* 0x0D */ 0,
    /* 0x0E */ 0,
    /* 0x0F */ 0,
    /* 0x10 */ PREVIOUS_TRACK, /* Previous Track */
    /* 0x11 */ 0,
    /* 0x12 */ 0,
    /* 0x13 */ 0,
    /* 0x14 */ 0,
    /* 0x15 */ 0,
    /* 0x16 */ 0,
    /* 0x17 */ 0,
    /* 0x18 */ 0,
    /* 0x19 */ NEXT_TRACK, /* Next Track */
    /* 0x1A */ 0,
    /* 0x1B */ 0,
    /* 0x1C */ KP_ENTER, /* KP EN */
    /* 0x1D */ R_CTRL, /* R CTRL */
    /* 0x1E */ 0,
    /* 0x1F */ 0,
    /* 0x20 */ MUTE, /* Mute */
    /* 0x21 */ CALCULATOR, /* Calculator */
    /* 0x22 */ PLAY_PAUSE, /* Play/Pause */
    /* 0x23 */ 0,
    /* 0x24 */ STOP, /* Stop */
    /* 0x25 */ 0,
    /* 0x26 */ 0,
    /* 0x27 */ 0,
    /* 0x28 */ 0,
    /* 0x29 */ 0,
    /* 0x2A */ 0,
    /* 0x2B */ 0,
    /* 0x2C */ 0,
    /* 0x2D */ 0,
    /* 0x2E */ VOLUME_DOWN, /* Volume Down */
    /* 0x2F */ 0,
    /* 0x30 */ VOLUME_UP, /* Volume Up */
    /* 0x31 */ 0,
    /* 0x32 */ WWW_HOME, /* WWW Home */
    /* 0x33 */ 0,
    /* 0x34 */ 0,
    /* 0x35 */ KP_SLASH, /* KP / */
    /* 0x36 */ 0,
    /* 0x37 */ PRNT_SCRN, /* PRNT SCRN */
    /* 0x38 */ R_ALT, /* R ALT */
    /* 0x39 */ 0,
    /* 0x3A */ 0,
    /* 0x3B */ 0,
    /* 0x3C */ 0,
    /* 0x3D */ 0,
    /* 0x3E */ 0,
    /* 0x3F */ 0,
    /* 0x40 */ 0,
    /* 0x41 */ 0,
    /* 0x42 */ 0,
    /* 0x43 */ 0,
    /* 0x44 */ 0,
    /* 0x45 */ 0,
    /* 0x46 */ 0,
    /* 0x47 */ HOME, /* HOME */
    /* 0x48 */ U_ARROW, /* U ARROW */
    /* 0x49 */ PG_UP, /* PG UP */
    /* 0x4A */ 0,
    /* 0x4B */ L_ARROW, /* L ARROW */
    /* 0x4C */ 0,
    /* 0x4D */ R_ARROW, /* R ARROW */
    /* 0x4E */ 0,
    /* 0x4F */ END, /* END */
    /* 0x50 */ D_ARROW, /* D ARROW */
    /* 0x51 */ PG_DN, /* PG DN */
    /* 0x52 */ INSERT, /* INSERT */
    /* 0x53 */ DELETE, /* DELETE */
    /* 0x54 */ 0,
    /* 0x55 */ 0,
    /* 0x56 */ 0,
    /* 0x57 */ 0,
    /* 0x58 */ 0,
    /* 0x59 */ 0,
    /* 0x5A */ 0,
    /* 0x5B */ L_GUI, /* L GUI */
    /* 0x5C */ R_GUI, /* R GUI */
    /* 0x5D */ APPS, /* APPS */
    /* 0x5E */ POWER, /* Power */
    /* 0x5F */ SLEEP, /* Sleep */
    /* 0x60 */ 0,
    /* 0x61 */ 0,
    /* 0x62 */ 0,
    /* 0x63 */ WAKE, /* Wake */
    /* 0x64 */ 0,
    /* 0x65 */ WWW_SEARCH, /* WWW Search */
    /* 0x66 */ WWW_FAVORITES, /* WWW Favorites */
    /* 0x67 */ WWW_REFRESH, /* WWW Refresh */
    /* 0x68 */ WWW_STOP, /* WWW Stop */
    /* 0x69 */ WWW_FORWARD, /* WWW Forward */
    /* 0x6A */ WWW_BACK, /* WWW Back */
    /* 0x6B */ MY_COMPUTER, /* My Computer */
    /* 0x6C */ E_MAIL, /* E-Mail */
    /* 0x6D */ MEDIA_SELECT, /* Media Select */
    /* 0x6E */ 0,
    /* 0x6F */ 0,
    /* 0x70 */ 0,
    /* 0x71 */ 0,
    /* 0x72 */ 0,
    /* 0x73 */ 0,
    /* 0x74 */ 0,
    /* 0x75 */ 0,
    /* 0x76 */ 0,
    /* 0x77 */ 0,
    /* 0x78 */ 0,
    /* 0x79 */ 0,
    /* 0x7A */ 0,
    /* 0x7B */ 0,
    /* 0x7C */ 0,
    /* 0x7D */ 0,
    /* 0x7E */ 0,
    /* 0x7F */ 0,
    /* 0x80 */ 0
};

char extended = false;

void handle_keyboard(){
    uint8_t raw_scancode = inb(KEYBOARD_PORT);
    uint8_t scancode = raw_scancode & 0x7f;
    char pressed = (raw_scancode >> 7) ? false : true;

    if (extended){
        printf("Received extended scancode 0xe0%x\n", raw_scancode);
        extended = false;
        return;
    }

    if(raw_scancode == 0xe0){
        extended = true;
        return;
    }

    printf("Scan code received: 0x%x\n", raw_scancode);
    
    if (pressed)
        printf("Pressed key: %c\n", keyboard_scancode[scancode]);
    else
        printf("Released key: %c\n", keyboard_scancode[scancode]);
}