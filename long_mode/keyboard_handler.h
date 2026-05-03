#ifndef KEYBOARD_HANDLER
#define KEYBOARD_HANDLER

#include <globals.h>

#define ESC 0x1b
#define DEL 0x7f
#define TAB 0x9
#define ENTER 0xa
#define L_CTRL 0x81
#define L_SHIFT 0x82
#define R_SHIFT 0x83
#define KP_ASTERISK 0x84
#define L_ALT 0x85
#define CAPS 0x86
#define F1 0xf1
#define F2 0xf2
#define F3 0xf3
#define F4 0xf4
#define F5 0xf5
#define F6 0xf6
#define F7 0xf7
#define F8 0xf8
#define F9 0xf9
#define F10 0xfa
#define F11 0xfb
#define F12 0xfc
#define NUM 0x87
#define SCROLL 0x88
#define KP_1 0x89
#define KP_2 0x8b
#define KP_3 0x8c
#define KP_4 0x8d
#define KP_5 0x8e
#define KP_6 0x8f
#define KP_7 0x90
#define KP_8 0x91
#define KP_9 0x92
#define KP_0 0x93
#define KP_PLUS 0x94
#define KP_MINUS 0x95
#define KP_DOT 0x96

#define PREVIOUS_TRACK 0x97
#define NEXT_TRACK 0x98
#define KP_ENTER 0x99
#define R_CTRL 0x9a
#define MUTE 0x9b
#define CALCULATOR 0x9c
#define PLAY_PAUSE 0x9d
#define STOP 0x9e
#define VOLUME_DOWN 0x9f
#define VOLUME_UP 0xa0
#define WWW_HOME 0xa1
#define KP_SLASH 0xa2
#define PRNT_SCRN 0xa3
#define R_ALT 0xa4
#define HOME 0xa5
#define U_ARROW 0xa6
#define L_ARROW 0xa7
#define R_ARROW 0xa8
#define D_ARROW 0xa9
#define PG_UP 0xaa
#define PG_DN 0xab
#define END 0xac
#define INSERT 0xad
#define DELETE 0xae
#define L_GUI 0xaf
#define R_GUI 0xb0
#define APPS 0xb1
#define POWER 0xb2
#define SLEEP 0xb3
#define WAKE 0xb4
#define SEARCH 0xb5
#define WWW_SEARCH 0xb6
#define WWW_REFRESH 0xb7
#define WWW_FAVORITES 0xb8
#define WWW_STOP 0xb9
#define WWW_FORWARD 0xba
#define WWW_BACK 0xbb
#define MY_COMPUTER 0xbc
#define E_MAIL 0xbd
#define MEDIA_SELECT 0xbe


#define KEYBOARD_PORT 0x60

typedef uint8_t keyboard_scancode_t;
typedef uint8_t keyboard_extended_scancode_t;

extern void handle_keyboard();

#endif