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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000141449190(char* pThis);   // 0x0000000141449190

// Scalar deleting destructor reached through a base at +0x10 (compiler-made in the original): runs the destructor
// body, then frees the whole object, which starts 0x10 bytes before this base.
// 0x00000001414492B0
void* sub_00000001414492B0(void* pObject, unsigned int nFlags)
{
    sub_0000000141449190(static_cast<char*>(pObject) + 0xB8);
    if (nFlags & 1)
    {
        void* pFull = reinterpret_cast<char*>(pObject) - 0x10;
        IAllocator* pAllocator = GetAllocator();
        if (pFull)
            pAllocator->Free(pFull);
    }
    return reinterpret_cast<char*>(pObject) - 0x10;
}
