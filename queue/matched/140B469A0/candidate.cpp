#include "D2R/Allocator.h"
// Storage whose allocator pointer is tagged: bit 0 set means the storage is not owned.
struct Storage_140B469A0
{
    unsigned long long nAllocator;   // 0x00
    void* pData;                     // 0x08
    unsigned char pad10[0x10];
};

struct Object_140B469A0
{
    const void* pVtbl;               // 0x00
    unsigned char pad08[0x38];
    Storage_140B469A0 tFirst;        // 0x40
    Storage_140B469A0 tSecond;       // 0x60
};
extern void* g_0000000141777478[];   // 0x0000000141777478

inline void Release_140B469A0(Storage_140B469A0* pStorage)
{
    if (!(*(unsigned char*)&pStorage->nAllocator & 1))
        ((IAllocator*)(pStorage->nAllocator & ~1ull))->Free(pStorage->pData);
}

// Scalar deleting destructor: frees both owned buffers, restores the base vtable, then frees the object when bit 0
// of the flags is set.
// 0x0000000140B469A0
Object_140B469A0* sub_0000000140B469A0(Object_140B469A0* pObject, unsigned int nFlags)
{
    Release_140B469A0(&pObject->tSecond);
    Release_140B469A0(&pObject->tFirst);
    pObject->pVtbl = (const char*)g_0000000141777478;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
