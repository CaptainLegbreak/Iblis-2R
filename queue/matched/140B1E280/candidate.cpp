// iblis: eh:sc
// Deletes a listed object: what it owns, its list link, then its memory.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
        _ReadWriteBarrier();   // non-original: keeps the two stores in this order
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// A Storm-style list link: the next field is a tagged end of the list or the next object, whose link sits at the
// same offset as in the object before it.
struct Link_140B1E280
{
    Link_140B1E280* pPrevLink;            // 0x00
    unsigned long long nNext;               // 0x08

    Link_140B1E280* GetNextLink()
    {
        unsigned long long n = nNext;
        if ((n & 1) || !n)
            return (Link_140B1E280*)(n & ~1ull);
        return (Link_140B1E280*)((int)((int)(long long)this - (int)pPrevLink->nNext) + n);
    }
    void Unlink()
    {
        if (pPrevLink)
        {
            GetNextLink()->pPrevLink = pPrevLink;
            pPrevLink->nNext = nNext;
            pPrevLink = nullptr;
            nNext = 0;
        }
    }
};
void sub_0000000140B1DD10(void* pOwned);   // 0x0000000140B1DD10
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_140B1E280
{
    Link_140B1E280 tLink;                 // 0x00
    char unk0x10[8];
    void* pOwned;                           // 0x18

    void Destroy() noexcept
    {
        sub_0000000140B1DD10(pOwned);
        tLink.Unlink();
    }
};

// 0x0000000140B1E280
Object_140B1E280* sub_0000000140B1E280(Object_140B1E280* pObject) noexcept
{
    pObject->Destroy();
    GetAllocator()->Free(pObject);
    return pObject;
}
