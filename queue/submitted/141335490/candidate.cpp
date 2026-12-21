#include "D2R/Allocator.h"

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
extern const char g_0000000141718768[];   // 0x0000000141718768
struct Table_14084BAD0;
void sub_0000000141335840(Table_14084BAD0* pThis);   // 0x0000000141335840

struct Object_141335490
{
    const void* pVtbl;                      // 0x00
    char* pName;                            // 0x08
    unsigned long long nNameSize;           // 0x10
    long long nNameCapacity;                // 0x18  negative: the text is in the local buffer
    char aNameBuffer[0x10];                 // 0x20
    void* pData;                            // 0x30
    unsigned long long nDataSize;           // 0x38
    long long nDataCapacity;                // 0x40  negative: not owned
    char tTable[0x10];                      // 0x48
};

// Scalar deleting destructor: destroys the table, frees the data buffer and the name, restores the base vtable and
// frees the object when bit 0 of the flags is set.
// 0x0000000141335490
Object_141335490* sub_0000000141335490(Object_141335490* pThis, unsigned int nFlags)
{
    sub_0000000141335840((Table_14084BAD0*)pThis->tTable);
    if (pThis->nDataCapacity >= 0)
    {
        void* p = pThis->pData;
        sub_0000000140BB4BD0()->Free(p);
        pThis->pData = nullptr;
    }
    if (pThis->nNameCapacity >= 0)
    {
        char* p = pThis->pName;
        sub_0000000140BB4BD0()->Free(p);
    }
    pThis->pVtbl = g_0000000141718768;
    if (nFlags & 1)
        operator delete(pThis, sizeof(Object_141335490));
    return pThis;
}
