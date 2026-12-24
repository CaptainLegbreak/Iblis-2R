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

extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const void* const g_00000001417294D8[];   // 0x00000001417294D8

struct ObjectStrc_1413D7600
{
    const void* pVtbl;                     // +0x00
    void* pUnk08;                          // +0x08
    void* pUnk10;                          // +0x10
    void* pUnk18;                          // +0x18

    ObjectStrc_1413D7600()
    {
        pVtbl = g_00000001417294D8;
        pUnk08 = nullptr;
        pUnk10 = nullptr;
        pUnk18 = nullptr;
    }

    static void* operator new(size_t nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 16);
    }
};

// 0x00000001413D7600
ObjectStrc_1413D7600* sub_00000001413D7600()
{
    return new ObjectStrc_1413D7600();
}
