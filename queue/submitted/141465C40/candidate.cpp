typedef unsigned long long size_t;

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct DefaultAllocator
{
    const void* pVtbl;
};

extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const void* const g_0000000141815FE8[];   // 0x0000000141815FE8

struct ObjectStrc_141465C40
{
    const void* pVtbl;                     // +0x00
    void* pUnk08;                          // +0x08
    void* pUnk10;                          // +0x10
    void* pUnk18;                          // +0x18

    ObjectStrc_141465C40()
    {
        pVtbl = g_0000000141815FE8;
        pUnk08 = nullptr;
        pUnk10 = nullptr;
        pUnk18 = nullptr;
    }

    static void* operator new(size_t nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 16);
    }
};

// 0x0000000141465C40
ObjectStrc_141465C40* sub_0000000141465C40()
{
    return new ObjectStrc_141465C40();
}
