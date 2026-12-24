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

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The buffer at +0x18 is reached through byte arithmetic: a typed member load lets the compiler drop the null
// test before the free.
// 0x0000000140F6A990
void* sub_0000000140F6A990(void* pObject, unsigned int nFlags)
{
    void*& rpBuffer = *reinterpret_cast<void**>(static_cast<char*>(pObject) + 0x38);
    if (rpBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(rpBuffer, 0);
        else
            sub_0000000140771F10(rpBuffer, 0);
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
