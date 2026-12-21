#include "D2R/Allocator.h"

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
extern const char g_00000001418103D8[];   // 0x00000001418103D8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520
{
    char aData[0x18];
};
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Array_140746DE0
{
    char aData[0x18];
    ~Array_140746DE0();   // 0x0000000140746DE0
};

struct Object_14141F700
{
    const void* pVtbl;                      // 0x00
    char* pName;                            // 0x08
    unsigned long long nNameSize;           // 0x10
    long long nNameCapacity;                // 0x18  negative: the text is in the local buffer
    char aNameBuffer[0x10];                 // 0x20
    void* p30;                              // 0x30
    Array_140746DE0 tFirst;                 // 0x38
    Array_140746DE0 tSecond;                // 0x50
    Array_140746DE0 tThird;                 // 0x68
    Array_140724520 tMessages;              // 0x80
};

// Scalar deleting destructor: destroys the message array and the three arrays, frees the name, restores the base
// vtable and frees the object when bit 0 of the flags is set.
// 0x000000014141F700
Object_14141F700* sub_000000014141F700(Object_14141F700* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001418103D8;
    sub_0000000140724520(&pThis->tMessages);
    pThis->tThird.~Array_140746DE0();
    pThis->tSecond.~Array_140746DE0();
    pThis->tFirst.~Array_140746DE0();
    if (pThis->nNameCapacity >= 0)
    {
        char* p = pThis->pName;
        sub_0000000140BB4BD0()->Free(p);
    }
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        operator delete(pThis, sizeof(Object_14141F700));
    return pThis;
}
