#ifndef GLOBALS
#define GLOBALS

#define NULL 0

#define true 1
#define false 0

#define STR(x) #x
#define XSTR(x) STR(x)

#define offsetof(st, m) \
    ((uint32_t)&(((st*)0)->m))

#define assert(cond) do{ \
if(!(cond)) panic("Assert trigghered in " __FILE__ " at line " XSTR(__LINE__) ": " #cond); \
}while(0)

typedef unsigned long long          uint64_t;
typedef unsigned int                uint32_t;
typedef unsigned short              uint16_t;
typedef unsigned char               uint8_t;

typedef long long                   int64_t;
typedef int                         int32_t;
typedef short                       int16_t;
typedef char                        int8_t;


extern void panic(char* s);
extern void loop();

static inline void out(uint16_t port, uint8_t value){
    __asm__ volatile(
        "outb %b0, %w1"
        :
        : "a"(value), "Nd"(port)
        : "memory"
    );
}

static inline uint8_t in(uint16_t port){
    uint8_t result;
    __asm__ volatile (
        "inb %w1, %b0"
        : "=a"(result)
        : "Nd"(port)
        : "memory"
    );
    return result;
}

static inline void io_wait(){
    out(0x80, 0x0);
}

#endif