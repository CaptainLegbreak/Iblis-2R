// Tears down the lazily created global object: destroys it, frees it through the default allocator (created on
// first use), then clears the pointer.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs only the object is passed here; the other arguments are unused on this path
extern char* g_0000000141E36AA0;   // 0x0000000141E36AA0

// 0x0000000140A2F450
void sub_0000000140A2F450()
{
    char* pObject = g_0000000141E36AA0;
    if (pObject)
    {
        Member_14006EFD0(pObject);
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = (IAllocator*)&g_DefaultAllocator;
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pObject);
    }
    g_0000000141E36AA0 = 0;
}
