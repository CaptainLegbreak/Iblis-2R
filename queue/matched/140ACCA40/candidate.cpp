#include "D2R/Allocator.h"
// Storage whose allocator pointer is tagged: bit 0 set means the storage is not owned.
struct Storage_140ACCA40
{
    unsigned long long nAllocator;   // 0x00
    void* pData;                     // 0x08
    unsigned char pad10[0x10];
};

struct Object_140ACCA40
{
    const void* pVtbl;               // 0x00
    unsigned char pad08[0x38];
    Storage_140ACCA40 tFirst;        // 0x40
    Storage_140ACCA40 tSecond;       // 0x60
};
extern void* g_000000014168A150[];   // 0x000000014168A150

inline void Release_140ACCA40(Storage_140ACCA40* pStorage)
{
    if (!(*(unsigned char*)&pStorage->nAllocator & 1))
        ((IAllocator*)(pStorage->nAllocator & ~1ull))->Free(pStorage->pData);
}

// Scalar deleting destructor: frees both owned buffers, restores the base vtable, then frees the object when bit 0
// of the flags is set.
// 0x0000000140ACCA40
Object_140ACCA40* sub_0000000140ACCA40(Object_140ACCA40* pObject, unsigned int nFlags)
{
    Release_140ACCA40(&pObject->tSecond);
    Release_140ACCA40(&pObject->tFirst);
    pObject->pVtbl = (const char*)g_000000014168A150;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
