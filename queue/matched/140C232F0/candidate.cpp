// Walks the second pending list (head at 0x141DBBA00) and, for each node's object, frees the block owned by
// the object its shared reference at +0xB0 points to, then drops that shared reference.
#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct RefCount_140C232F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Holder_140C232F0
{
    void* pOwned;                           // 0x00
};

struct Object_140C232F0
{
    char unk0x00[0xB0];
    Holder_140C232F0* pHolder;              // 0xB0
    RefCount_140C232F0* pRep;               // 0xB8
};

struct Node_140C230E0
{
    Object_140C232F0* pObject;              // 0x00
    char unk0x08[0x28];
    Node_140C230E0* pNext;                  // 0x30
};

extern Node_140C230E0* g_0000000141DBBA00;   // 0x0000000141DBBA00

// 0x0000000140C232F0
void sub_0000000140C232F0()
{
    for (Node_140C230E0* pNode = g_0000000141DBBA00; pNode; pNode = pNode->pNext)
    {
        Object_140C232F0* pObject = pNode->pObject;
        if (!pObject)
            continue;
        if (pObject->pHolder)
        {
            void* pOwned = pObject->pHolder->pOwned;
            pObject->pHolder->pOwned = nullptr;
            if (pOwned)
                GetAllocator()->Free(pOwned);
        }
        RefCount_140C232F0* pRep = pObject->pRep;
        pObject->pHolder = nullptr;
        pObject->pRep = nullptr;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
}
