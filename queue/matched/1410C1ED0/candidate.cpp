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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Tree;
struct Deque;
struct Tree_00000001410C3710;
void sub_00000001400E8000(Tree* pTree);   // 0x00000001400E8000
void sub_00000001410C3660(Deque* self);   // 0x00000001410C3660
void sub_00000001410C3710(Tree_00000001410C3710* pTree);   // 0x00000001410C3710

struct RefCount_1410C1ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_00000001416D8618[];   // 0x00000001416D8618
extern const char g_0000000141672B70[];   // 0x0000000141672B70

struct Object_1410C1ED0
{
    const void* pVtbl;                  // 0x00
    char tTree8[0x30 - 0x08];           // 0x08
    void* pShared;                      // 0x30
    RefCount_1410C1ED0* pRep;           // 0x38
    char tDeque[0x60 - 0x40];           // 0x40
    char tTree60[0x18];                 // 0x60
};

// 0x00000001410C1ED0
Object_1410C1ED0* sub_00000001410C1ED0(Object_1410C1ED0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416D8618;
    sub_00000001400E8000((Tree*)pObject->tTree60);
    sub_00000001410C3660((Deque*)pObject->tDeque);
    if (RefCount_1410C1ED0* pRep = pObject->pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
    sub_00000001410C3710((Tree_00000001410C3710*)pObject->tTree8);
    pObject->pVtbl = g_0000000141672B70;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
