#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FCA570(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140FCA7F0;
void sub_0000000140FCA7F0(Entry_140FCA7F0* pEntries, int nUnused, int nCount);   // 0x0000000140FCA7F0

struct Buffer_140FCA570
{
    void* pData;                            // 0x00
    char unk0x08[8];

    __forceinline ~Buffer_140FCA570()
    {
        if (pData)
        {
            Free_140FCA570(pData);
            pData = nullptr;
        }
    }
};
struct Array_140FCA570
{
    void* pEntries;                         // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ~Array_140FCA570()
    {
        if (pEntries)
        {
            sub_0000000140FCA7F0((Entry_140FCA7F0*)pEntries, 0, nCount);
            if (pEntries)
            {
                Free_140FCA570(pEntries);
                pEntries = nullptr;
            }
        }
    }
};

struct Object_140FCA570
{
    char unk0x008[0x10];
    Array_140FCA570 t018;                   // 0x18
    Buffer_140FCA570 t028;                  // 0x28
    char unk0x038[8];
    Buffer_140FCA570 t040;                  // 0x40

    Object_140FCA570();
    virtual ~Object_140FCA570() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FCA570::Object_140FCA570() {}

// 0x0000000140FCA570 thunk vdtor:Object_140FCA570
