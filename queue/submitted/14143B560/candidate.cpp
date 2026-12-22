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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141812CD0[];   // 0x0000000141812CD0
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_14143B560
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
struct SharedPtr_14143B560
{
    void* pObject;
    RefCount_14143B560* pRep;
};
struct Object_14143B560;
void sub_0000000141439490(Object_14143B560* pObject);   // 0x0000000141439490
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_14143B560
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0xE0];
    SharedPtr_14143B560 tShared;          // 0xE8
};

// 0x000000014143B560
Object_14143B560* sub_000000014143B560(Object_14143B560* pObject, unsigned int nFlags)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&]() mutable -> Object_14143B560*
    {
            return [&pObject, nFlags]() mutable -> Object_14143B560*
            { unsigned int& l_nFlags = nFlags;
            pObject->pVtbl = g_0000000141812CD0;
            if (pObject->tShared.pRep)
                pObject->tShared.pRep->Release();
            sub_0000000141439490(pObject);
            if (l_nFlags & 1)
                GetAllocator()->Free(pObject);
            return pObject;
    }();
}();
}
