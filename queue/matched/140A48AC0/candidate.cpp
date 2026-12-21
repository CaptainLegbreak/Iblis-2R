union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_140A48AC0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

inline Held_140A48AC0* GetHeld_140A48AC0(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_140A48AC0*)(pTagged->nValue & ~1ull) : (Held_140A48AC0*)pTagged;
}

inline void DestroyHeld_140A48AC0(Tagged14005F1C0* pTagged)
{
    Held_140A48AC0* pHeld = GetHeld_140A48AC0(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

inline void ReleaseHeld_140A48AC0(Tagged14005F1C0* pTagged)
{
    if (GetHeld_140A48AC0(pTagged))
        GetHeld_140A48AC0(pTagged)->Release();
}

struct Owned_140A48AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Close();
};

struct Node_140A48AC0
{
    char unk0x00[0x08];
    Owned_140A48AC0* pOwned;                // 0x08
    char unk0x10[0x28 - 0x10];
    void* p28;                              // 0x28, non-null: the held object is live
    char unk0x30[0x08];
    Tagged14005F1C0 tHeld;                  // 0x38
};

struct IAllocator_140A48AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pool_140A48AC0
{
    char unk0x00[0x10];
    IAllocator_140A48AC0* pAllocator;       // 0x10
};

struct Scope_140A48AC0
{
    Tagged14005F1C0* pHeld;                 // 0x00
    Pool_140A48AC0* pPool;                  // 0x08
    Node_140A48AC0** ppNode;                // 0x10
    bool bActive;                           // 0x18
};

// Ends the scope when it is active: releases its held object, then releases, closes, destroys and frees the node.
// 0x0000000140A48AC0
void sub_0000000140A48AC0(Scope_140A48AC0* pThis)
{
    if (!pThis->bActive)
        return;
    ReleaseHeld_140A48AC0(pThis->pHeld);
    Pool_140A48AC0* pPool = pThis->pPool;
    Node_140A48AC0* pNode = *pThis->ppNode;
    if (!pNode)
        return;
    if (pNode->p28)
        ReleaseHeld_140A48AC0(&pNode->tHeld);
    if (pNode->pOwned)
    {
        pNode->pOwned->Close();
        pNode->pOwned = nullptr;
    }
    IAllocator_140A48AC0* pAllocator = pPool->pAllocator;
    DestroyHeld_140A48AC0(&pNode->tHeld);
    pAllocator->Free(pNode);
}
