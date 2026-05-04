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

#define CR0_EM (1 << 2)
#define CR0_MP (1 << 1)

#define CR4_OSFXSR (1 << 9)
#define CR4_OSXMMEXCPT (1 << 10)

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

extern void write_msr(uint32_t msr, uint64_t value);
extern uint64_t read_msr(uint32_t msr);

__attribute__((section(".boot_text.globals.outb")))
static inline void outb(uint16_t port, uint8_t value){
    __asm__ volatile(
        "outb %b0, %w1"
        :
        : "a"(value), "Nd"(port)
        : "memory"
    );
}

__attribute__((section(".boot_text.globals.inb")))
static inline uint8_t inb(uint16_t port){
    uint8_t result;
    __asm__ volatile (
        "inb %w1, %b0"
        : "=a"(result)
        : "Nd"(port)
        : "memory"
    );
    return result;
}

__attribute__((section(".boot_text.globals.outw")))
static inline void outw(uint16_t port, uint16_t value){
    __asm__ volatile(
        "outw %w0, %w1"
        :
        : "a"(value), "Nd"(port)
        : "memory"
    );
}

__attribute__((section(".boot_text.globals.inw")))
static inline uint16_t inw(uint16_t port){
    uint16_t result;
    __asm__ volatile (
        "inw %w1, %w0"
        : "=a"(result)
        : "Nd"(port)
        : "memory"
    );
    return result;
}

__attribute__((section(".boot_text.globals.io_wait")))
static inline void io_wait(){
    outb(0x80, 0x0);
}


extern uint64_t read_cr0();
extern void write_cr0(uint64_t cr0);

extern uint64_t read_cr4();
extern void write_cr4(uint64_t cr4);

#endif