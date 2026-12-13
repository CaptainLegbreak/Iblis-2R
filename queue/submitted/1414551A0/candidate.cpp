// A deleting destructor reached through a secondary base: the destructor, then the whole object goes back to the default allocator (inlined).
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

void sub_0000000141455200(char* pBase);   // 0x0000000141455200

// 0x00000001414551A0
char* sub_00000001414551A0(char* pBase, unsigned int nFlags)
{
    sub_0000000141455200(pBase);
    if (nFlags & 1)
    {
        char* pObject = pBase - 0x58;
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pBase - 0x58;
}
