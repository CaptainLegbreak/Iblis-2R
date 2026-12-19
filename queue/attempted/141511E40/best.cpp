#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140746DE0;
struct Array_140746DE0
{
    String_140746DE0** ppData;
    int nCapacity, nCount;
    ~Array_140746DE0();   // 0x0000000140746DE0
};

extern const char g_0000000141820928[];   // 0x0000000141820928
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object_141511E40
{
    const void* pVtbl;                      // 0x00
    void* pBuffer;                          // 0x08
    char _unk0x10[8];
    long long nCapacity;                    // 0x18, negative when the buffer is not owned
    char _unk0x20[0x58];
    Array_140746DE0 tStrings;               // 0x78
};

void sub_0000000141511EE0(Object_141511E40* pObject);   // 0x0000000141511EE0

// Scalar deleting destructor: releases the strings and the owned buffer, then frees the object when asked.
// 0x0000000141511E40
Object_141511E40* sub_0000000141511E40(Object_141511E40* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141820928;
    sub_0000000141511EE0(pObject);
    pObject->tStrings.~Array_140746DE0();
    if (pObject->nCapacity >= 0)
    {
        void* pBuffer = pObject->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
    }
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        pAllocator->Free(pObject);
    }
    return pObject;
}
