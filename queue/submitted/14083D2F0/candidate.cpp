// Scalar deleting destructor: destroys the owned object at +0x8 (if any), then frees through the default allocator
// when bit 0 is set.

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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct Owner_14083D2F0
{
    void* pVtbl;
    void* pOwned;                               // 0x08
};

void sub_000000014094EC60(void* pOwned);   // 0x000000014094EC60
// iblis: differs called here with the owned object in rcx; the other unit only forwards to it with no arguments

// 0x000000014083D2F0
Owner_14083D2F0* sub_000000014083D2F0(Owner_14083D2F0* pObject, unsigned int nFlags)
{
    if (pObject->pOwned)
        sub_000000014094EC60(pObject->pOwned);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
