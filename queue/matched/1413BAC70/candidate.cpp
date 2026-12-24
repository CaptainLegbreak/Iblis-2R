struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

void sub_00000001413BAB50(char* pThis);   // 0x00000001413BAB50

// Scalar deleting destructor reached through a base at +0x10 (compiler-made in the original): runs the destructor
// body, then frees the whole object, which starts 0x10 bytes before this base.
// 0x00000001413BAC70
void* sub_00000001413BAC70(void* pObject, unsigned int nFlags)
{
    sub_00000001413BAB50(static_cast<char*>(pObject) + 0xB8);
    if (nFlags & 1)
    {
        void* pFull = reinterpret_cast<char*>(pObject) - 0x10;
        IAllocator* pAllocator = GetAllocator();
        if (pFull)
            pAllocator->Free(pFull);
    }
    return reinterpret_cast<char*>(pObject) - 0x10;
}
