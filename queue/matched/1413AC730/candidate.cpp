// Scalar deleting destructor: lets go of the shared object, then runs the base destructor.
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141725DC8[];   // 0x0000000141725DC8
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_1413AC730
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct SharedPtr_1413AC730
{
    void* pObject;
    RefCount_1413AC730* pRep;
};
struct Object_1413AC730;
void sub_00000001413AA660(Object_1413AC730* pObject);   // 0x00000001413AA660
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_1413AC730
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0xE0];
    SharedPtr_1413AC730 tShared;          // 0xE8
};

// 0x00000001413AC730
Object_1413AC730* sub_00000001413AC730(Object_1413AC730* pObject, unsigned int nFlags)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&]() mutable -> Object_1413AC730*
    {
            return [&pObject, nFlags]() mutable -> Object_1413AC730*
            { unsigned int& l_nFlags = nFlags;
            pObject->pVtbl = g_0000000141725DC8;
            if (pObject->tShared.pRep)
                pObject->tShared.pRep->Release();
            sub_00000001413AA660(pObject);
            if (l_nFlags & 1)
                GetAllocator()->Free(pObject);
            return pObject;
    }();
}();
}
