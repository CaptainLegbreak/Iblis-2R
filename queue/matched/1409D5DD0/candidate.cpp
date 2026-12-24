union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_1409D5DD0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

inline Held_1409D5DD0* GetHeld_1409D5DD0(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_1409D5DD0*)(pTagged->nValue & ~1ull) : (Held_1409D5DD0*)pTagged;
}

inline void DestroyHeld_1409D5DD0(Tagged14005F1C0* pTagged)
{
    Held_1409D5DD0* pHeld = GetHeld_1409D5DD0(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

inline void ReleaseHeld_1409D5DD0(Tagged14005F1C0* pTagged)
{
    if (GetHeld_1409D5DD0(pTagged))
        GetHeld_1409D5DD0(pTagged)->Release();
}

struct Owned_1409D5DD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Close();
};

struct Node_1409D5DD0
{
    char unk0x00[0x08];
    Owned_1409D5DD0* pOwned;                // 0x08
    char unk0x10[0x28 - 0x10];
    void* p28;                              // 0x28, non-null: the held object is live
    char unk0x30[0x08];
    Tagged14005F1C0 tHeld;                  // 0x38
};

struct IAllocator_1409D5DD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pool_1409D5DD0
{
    char unk0x00[0x10];
    IAllocator_1409D5DD0* pAllocator;       // 0x10
};

struct Scope_1409D5DD0
{
    Tagged14005F1C0* pHeld;                 // 0x00
    Pool_1409D5DD0* pPool;                  // 0x08
    Node_1409D5DD0** ppNode;                // 0x10
    bool bActive;                           // 0x18
};

// Ends the scope when it is active: releases its held object, then releases, closes, destroys and frees the node.
// 0x00000001409D5DD0
void sub_00000001409D5DD0(Scope_1409D5DD0* pThis)
{
    if (!pThis->bActive)
        return;
    ReleaseHeld_1409D5DD0(pThis->pHeld);
    Pool_1409D5DD0* pPool = pThis->pPool;
    Node_1409D5DD0* pNode = *pThis->ppNode;
    if (!pNode)
        return;
    if (pNode->p28)
        ReleaseHeld_1409D5DD0(&pNode->tHeld);
    if (pNode->pOwned)
    {
        pNode->pOwned->Close();
        pNode->pOwned = nullptr;
    }
    IAllocator_1409D5DD0* pAllocator = pPool->pAllocator;
    DestroyHeld_1409D5DD0(&pNode->tHeld);
    pAllocator->Free(pNode);
}
