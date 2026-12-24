struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();virtual void Slot3();virtual void Free(void*);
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

inline void operator delete(void* p, unsigned long long) noexcept
{
    auto pAllocator = GetAllocator();
    if (p)
        pAllocator->Free(p);
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_141295520
{
    char aBase[0x178];
    ~Object_141295520() noexcept;   // 0x00000001412953E0
};

struct String_1412A0100
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[16];

    ~String_1412A0100() noexcept
    {
        if (nCapacity >= 0)
        {
            auto pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1412A0100 : Object_141295520
{
    String_1412A0100 tFirst;
    String_1412A0100 tSecond;
};

// 0x00000001412A0100
Object_1412A0100* sub_00000001412A0100(Object_1412A0100* pThis, unsigned int nFlags) noexcept
{
    pThis->~Object_1412A0100();
    if (nFlags & 1)
        operator delete(pThis, sizeof(*pThis));
    return pThis;
}
