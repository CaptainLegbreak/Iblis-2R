extern void* g_000000014179D040[];   // 0x000000014179D040

// A one-pointer callable as the screen passes it on: its vtable and the captured value.
struct Callable_140D25A50
{
    void** pVtbl;
    void* pCapture;
    void* pUnused10;
    void* pUnused18;
    void* pUnused20;
    void* pUnused28;
};

struct Node_140D25A50
{
    Node_140D25A50* pNext;                  // 0x00
    unsigned char nKey;                     // 0x08
};

struct HashSet_140D25A50
{
    unsigned long long nBuckets;            // 0x00
    Node_140D25A50** ppBuckets;             // 0x08
};

struct Context_140D25A50
{
    char pad00[0x58];
    HashSet_140D25A50 tSecondary;           // 0x58
    char pad68[0xC0 - 0x68];
    HashSet_140D25A50 tPrimary;             // 0xC0
};

struct Mode_140D25A50
{
    unsigned char nKey;                     // 0x00
    char pad01[0x8 - 0x1];
    bool bSecondary;                        // 0x08
};

struct Parent_140D25A50
{
    char pad00[0x28];
    bool bActive;                           // 0x28
};

struct Screen_140D25A50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Close(int nReason);                        // 0x20
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Visit(Callable_140D25A50* pCallable);      // 0x78

    void* p08;                              // 0x08
    Mode_140D25A50* pMode;                  // 0x10
    char pad18[0x28 - 0x18];
    bool bActive;                           // 0x28
    char pad29[0x30 - 0x29];
    Parent_140D25A50* pParent;              // 0x30
    Context_140D25A50* pContext;            // 0x38

    void Attach(Context_140D25A50* pNewContext, bool bForce);
};

// MurmurHash3's 64-bit finalizer, without its last step.
inline unsigned long long Hash_140D25A50(unsigned long long nKey)
{
    unsigned long long h = nKey * 0xff51afd7ed558ccdULL;
    h = (h >> 33) ^ h;
    h *= 0xc4ceb9fe1a85ec53ULL;
    return (h >> 33) ^ h;
}

// Takes the context: active when the parent is (unless forced), else when the mode's key is in the context's set for
// that mode. Then lets the context visit it, and closes when not active.
// 0x0000000140D25A50
void Screen_140D25A50::Attach(Context_140D25A50* pNewContext, bool bForce)
{
    pContext = pNewContext;
    if (!bForce && pParent && pParent->bActive == true)
    {
        bActive = true;
    }
    else
    {
        Mode_140D25A50* pModeValue = pMode;
        HashSet_140D25A50* pSet = pModeValue->bSecondary ? &pNewContext->tSecondary : &pNewContext->tPrimary;
        unsigned char nKey = pModeValue > (Mode_140D25A50*)0 ? pModeValue->nKey : 0;
        Node_140D25A50** ppBuckets = pSet->ppBuckets;
        if (ppBuckets)
        {
            Node_140D25A50** ppSlot = &ppBuckets[Hash_140D25A50(nKey) & (pSet->nBuckets - 1)];
            for (Node_140D25A50* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
                ppSlot = &pNode->pNext;
            if (*ppSlot)
            {
                bActive = true;
                goto visit;
            }
        }
        bActive = false;
    }
visit:
    Callable_140D25A50 tCallable;
    tCallable.pVtbl = g_000000014179D040;
    tCallable.pCapture = pNewContext;
    Visit(&tCallable);
    if (bActive != true)
        Close(0);
}
