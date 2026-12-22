#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F6BAA0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_140F07E70;
void sub_0000000140F07E70(Entry_140F07E70* pEntries, int nNewCount, unsigned int nOldCount);   // 0x0000000140F07E70
void sub_00000001407EE620(void* pData, int nFirst, unsigned int nCount);   // 0x00000001407EE620
struct Array_140F6BB90;
void sub_0000000140F6BB90(Array_140F6BB90* pThis);   // 0x0000000140F6BB90
struct Array_1407E4710;
void sub_00000001407E4710(Array_1407E4710* self);   // 0x00000001407E4710


// An array whose memory comes from the free hook's allocator.
template <class T, void (*pfnDestroy)(T* pEntries, int nFirst, unsigned int nCount)>
struct Array_140F6BAA0
{
    T* pEntries;                            // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ~Array_140F6BAA0()
    {
        if (pEntries)
        {
            pfnDestroy(pEntries, 0, nCount);
            if (pEntries)
            {
                Free_140F6BAA0(pEntries);
                pEntries = nullptr;
            }
        }
    }
};
struct MemberA_140F6BAA0
{
    char data[0x10];

    __forceinline ~MemberA_140F6BAA0() { sub_00000001407E4710((Array_1407E4710*)this); }
};
struct MemberB_140F6BAA0
{
    char data[0x10];

    __forceinline ~MemberB_140F6BAA0() { sub_0000000140F6BB90((Array_140F6BB90*)this); }
};
struct Object_140F6BAA0
{
    char unk0x008[0x10];
    Array_140F6BAA0<void, sub_00000001407EE620> t018;   // 0x18
    Array_140F6BAA0<Entry_140F07E70, sub_0000000140F07E70> t028;   // 0x28
    MemberA_140F6BAA0 t038;                 // 0x38
    MemberB_140F6BAA0 t048;                 // 0x48

    Object_140F6BAA0();
    virtual ~Object_140F6BAA0() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140F6BAA0::Object_140F6BAA0() {}

// 0x0000000140F6BAA0 thunk vdtor:Object_140F6BAA0
