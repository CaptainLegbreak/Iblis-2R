// Scalar deleting destructor: frees the buffer through the installed free hook (or the default free) and forgets it,
// then frees the object when bit 0 of the flags is set.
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

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The buffer at +0x18 is reached through byte arithmetic: a typed member load lets the compiler drop the null
// test before the free.
// 0x0000000140F6C990
void* sub_0000000140F6C990(void* pObject, unsigned int nFlags)
{
    void*& rpBuffer = *reinterpret_cast<void**>(static_cast<char*>(pObject) + 0x18);
    if (rpBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(rpBuffer, 0);
        else
            sub_00000001407E3030(rpBuffer, 0);
        rpBuffer = 0;
    }
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
