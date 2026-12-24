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

struct Object_1402D9CC0
{
    ~Object_1402D9CC0();   // 0x00000001402D9CC0
};

// Scalar deleting destructor (compiler-made in the original): entered through the base at +0x80: runs the
// object's destructor body, then frees the object when asked to.
// 0x00000001402DD4F0
void* sub_00000001402DD4F0(void* pBase, unsigned int nFlags)
{
    pBase = reinterpret_cast<char*>(pBase) - 0x80;
    static_cast<Object_1402D9CC0*>(pBase)->~Object_1402D9CC0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pBase)
            pAllocator->Free(pBase);
    }
    return pBase;
}
