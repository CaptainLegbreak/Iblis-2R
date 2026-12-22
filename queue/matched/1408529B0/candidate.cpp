#include <string.h>
#include <new>
// iblis: std:c++17

struct Allocator_1408529B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern void** g_0000000141D0B5C0;   // 0x0000000141D0B5C0

// A string with room for 154 characters in place; the flag beside the capacity marks that storage.
struct String_1408529B0
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInPlace : 1;
    char aText[160];                        // 0x18

    String_1408529B0()
    {
        memset(&nLength, 0, sizeof(String_1408529B0) - sizeof(pText));
    }
    void Initialize()
    {
        nLength = 0;
        pText = aText;
        bInPlace = 1;
        *pText = 0;
        nCapacity = 154;
    }
};

struct Object_1408529B0
{
    int n0;                                 // 0x00
    unsigned char b4;                       // 0x04
    char pad5[3];
    unsigned long long n8;                  // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    int n20;                                // 0x20
    unsigned char b24;                      // 0x24
    char pad25[3];
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
    String_1408529B0 t38;                   // 0x38
    unsigned long long nF0;                 // 0xF0
    unsigned long long nF8;                 // 0xF8

    Object_1408529B0() : pad5{}, pad25{}
    {
        n0 = 0;
        b4 = 4;
        n8 = 0;
        n10 = 0;
        n18 = 0;
        n20 = 0;
        b24 = 0;
        n28 = 0;
        n30 = 0;
        t38.Initialize();
        nF0 = 0;
        nF8 = 0;
    }
};

// Makes an empty object from the global allocator.
// 0x00000001408529B0
Object_1408529B0* sub_00000001408529B0()
{
    return new (((Allocator_1408529B0*)&g_0000000141D0B5C0)->Alloc(256, 8)) Object_1408529B0;
}
