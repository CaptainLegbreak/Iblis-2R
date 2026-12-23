#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14104E840(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_14104EAC0;
void sub_000000014104EAC0(Entry_14104EAC0* pEntries, int nUnused, int nCount);   // 0x000000014104EAC0

struct Buffer_14104E840
{
    void* pData;                            // 0x00
    char unk0x08[8];

    __forceinline ~Buffer_14104E840()
    {
        if (pData)
        {
            Free_14104E840(pData);
            pData = nullptr;
        }
    }
};
struct Array_14104E840
{
    void* pEntries;                         // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ~Array_14104E840()
    {
        if (pEntries)
        {
            sub_000000014104EAC0((Entry_14104EAC0*)pEntries, 0, nCount);
            if (pEntries)
            {
                Free_14104E840(pEntries);
                pEntries = nullptr;
            }
        }
    }
};

struct Object_14104E840
{
    char unk0x008[0x10];
    Array_14104E840 t018;                   // 0x18
    Buffer_14104E840 t028;                  // 0x28
    char unk0x038[8];
    Buffer_14104E840 t040;                  // 0x40

    Object_14104E840();
    virtual ~Object_14104E840() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14104E840::Object_14104E840() {}

// 0x000000014104E840 thunk vdtor:Object_14104E840
