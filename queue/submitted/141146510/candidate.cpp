// Deleting destructor: destroys the tree at +0x60, the deque at +0x40, releases the shared pointer at +0x30 and the
// tree at +8, resets the base vtable and frees the object through the default allocator when asked.
#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Tree;
struct Deque;
struct Tree_0000000141147D50;
void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0
void sub_0000000141147CA0(Deque* self);   // 0x0000000141147CA0
void sub_0000000141147D50(Tree_0000000141147D50* pTree);   // 0x0000000141147D50

struct RefCount_141146510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_00000001417C5C28[];   // 0x00000001417C5C28
extern const char g_000000014175FD70[];   // 0x000000014175FD70

struct Object_141146510
{
    const void* pVtbl;                  // 0x00
    char tTree8[0x30 - 0x08];           // 0x08
    void* pShared;                      // 0x30
    RefCount_141146510* pRep;           // 0x38
    char tDeque[0x60 - 0x40];           // 0x40
    char tTree60[0x18];                 // 0x60
};

// 0x0000000141146510
Object_141146510* sub_0000000141146510(Object_141146510* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417C5C28;
    sub_00000001401046B0((Tree*)pObject->tTree60);
    sub_0000000141147CA0((Deque*)pObject->tDeque);
    if (RefCount_141146510* pRep = pObject->pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
    sub_0000000141147D50((Tree_0000000141147D50*)pObject->tTree8);
    pObject->pVtbl = g_000000014175FD70;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
