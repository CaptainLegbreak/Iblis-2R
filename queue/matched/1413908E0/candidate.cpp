#include "D2R/Allocator.h"

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
extern const char g_0000000141723518[];   // 0x0000000141723518
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820
{
    char aData[0x18];
};
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Array_1406D70E0
{
    char aData[0x18];
    ~Array_1406D70E0();   // 0x00000001406D70E0
};

struct Object_1413908E0
{
    const void* pVtbl;                      // 0x00
    char* pName;                            // 0x08
    unsigned long long nNameSize;           // 0x10
    long long nNameCapacity;                // 0x18  negative: the text is in the local buffer
    char aNameBuffer[0x10];                 // 0x20
    void* p30;                              // 0x30
    Array_1406D70E0 tFirst;                 // 0x38
    Array_1406D70E0 tSecond;                // 0x50
    Array_1406D70E0 tThird;                 // 0x68
    Array_1406B4820 tMessages;              // 0x80
};

// Scalar deleting destructor: destroys the message array and the three arrays, frees the name, restores the base
// vtable and frees the object when bit 0 of the flags is set.
// 0x00000001413908E0
Object_1413908E0* sub_00000001413908E0(Object_1413908E0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141723518;
    sub_00000001406B4820(&pThis->tMessages);
    pThis->tThird.~Array_1406D70E0();
    pThis->tSecond.~Array_1406D70E0();
    pThis->tFirst.~Array_1406D70E0();
    if (pThis->nNameCapacity >= 0)
    {
        char* p = pThis->pName;
        sub_0000000140B3AC60()->Free(p);
    }
    pThis->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        operator delete(pThis, sizeof(Object_1413908E0));
    return pThis;
}
