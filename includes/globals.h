#ifndef GLOBALS
#define GLOBALS

#define NULL 0

#define STR(x) #x
#define XSTR(x) STR(x)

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

#endif