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

void sub_0000000141356F40(void* pMember);   // 0x0000000141356F40

// Scalar deleting destructor (compiler-made in the original): entered through the base at +0x88: runs the
// object's destructor body, then frees the object when asked to.
// 0x0000000141358080
void* sub_0000000141358080(void* pBase, unsigned int nFlags)
{
    pBase = reinterpret_cast<char*>(pBase) - 0x88;
    sub_0000000141356F40(pBase);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pBase)
            pAllocator->Free(pBase);
    }
    return pBase;
}
