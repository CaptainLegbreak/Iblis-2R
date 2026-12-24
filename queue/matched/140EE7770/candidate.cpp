#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140EE7770(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140E83B40;
void sub_0000000140E83B40(Entry_140E83B40* pEntries, int nNewCount, unsigned int nOldCount);   // 0x0000000140E83B40
void sub_000000014077D500(void* pData, int nFirst, unsigned int nCount);   // 0x000000014077D500
struct Array_140EE7860;
void sub_0000000140EE7860(Array_140EE7860* pThis);   // 0x0000000140EE7860
struct Array_1407735F0;
void sub_00000001407735F0(Array_1407735F0* self);   // 0x00000001407735F0


// An array whose memory comes from the free hook's allocator.
template <class T, void (*pfnDestroy)(T* pEntries, int nFirst, unsigned int nCount)>
struct Array_140EE7770
{
    T* pEntries;                            // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ~Array_140EE7770()
    {
        if (pEntries)
        {
            pfnDestroy(pEntries, 0, nCount);
            if (pEntries)
            {
                Free_140EE7770(pEntries);
                pEntries = nullptr;
            }
        }
    }
};
struct MemberA_140EE7770
{
    char data[0x10];

    __forceinline ~MemberA_140EE7770() { sub_00000001407735F0((Array_1407735F0*)this); }
};
struct MemberB_140EE7770
{
    char data[0x10];

    __forceinline ~MemberB_140EE7770() { sub_0000000140EE7860((Array_140EE7860*)this); }
};
struct Object_140EE7770
{
    char unk0x008[0x10];
    Array_140EE7770<void, sub_000000014077D500> t018;   // 0x18
    Array_140EE7770<Entry_140E83B40, sub_0000000140E83B40> t028;   // 0x28
    MemberA_140EE7770 t038;                 // 0x38
    MemberB_140EE7770 t048;                 // 0x48

    Object_140EE7770();
    virtual ~Object_140EE7770() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140EE7770::Object_140EE7770() {}

// 0x0000000140EE7770 thunk vdtor:Object_140EE7770
