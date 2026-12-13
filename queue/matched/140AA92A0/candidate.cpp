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
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs only the object is passed here; the other arguments are unused on this path
extern char* g_0000000141F25D10;   // 0x0000000141F25D10

// 0x0000000140AA92A0
void sub_0000000140AA92A0()
{
    char* pObject = g_0000000141F25D10;
    if (pObject)
    {
        sub_0000000140085E30(pObject);
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pObject);
    }
    g_0000000141F25D10 = 0;
}
