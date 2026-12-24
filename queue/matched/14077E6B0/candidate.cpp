extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_14077E6B0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

extern const char g_0000000141668FF8[];   // 0x0000000141668FF8
struct Owner_14077E540;
void sub_000000014077E540(Owner_14077E540* pMember);   // 0x000000014077E540
struct Node_14077E5F0
{
    ~Node_14077E5F0();   // 0x000000014077E5F0
};

struct Object_14077E6B0
{
    const void* pVtbl;                      // 0x00
    char a08[0x18];
    Shared_14077E6B0* pShared;              // 0x20
    char a28[8];
    char a30[1];                            // 0x30
};

// Scalar deleting destructor: destroys the member at 0x30, drops the shared reference, runs the base destructor,
// then frees the object when bit 0 of the flags is set.
// 0x000000014077E6B0
Object_14077E6B0* sub_000000014077E6B0(Object_14077E6B0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141668FF8;
    sub_000000014077E540(reinterpret_cast<Owner_14077E540*>(pThis->a30));
    Shared_14077E6B0* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    ((Node_14077E5F0*)pThis)->~Node_14077E5F0();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
