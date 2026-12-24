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
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448

void sub_00000001413BAB50(char* pBase);   // 0x00000001413BAB50

// 0x00000001413BAAE0
char* sub_00000001413BAAE0(char* pBase, unsigned int nFlags)
{
    sub_00000001413BAB50(pBase);
    if (nFlags & 1)
    {
        char* pObject = pBase - 0x58;
        IAllocator* pAllocator = g_0000000141E3F510;
        if (!pAllocator)
        {
            g_0000000141E3F448.pVtbl = g_000000014169B820;
            pAllocator = (IAllocator*)&g_0000000141E3F448;
            g_0000000141E3F510 = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pBase - 0x58;
}
