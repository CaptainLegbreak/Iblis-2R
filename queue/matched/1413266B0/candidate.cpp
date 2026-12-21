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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_14131BAD0
{
    char aBase[0x178];
    ~Object_14131BAD0() noexcept;   // 0x000000014131B990
};

struct String_1413266B0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[16];

    ~String_1413266B0() noexcept
    {
        if (nCapacity >= 0)
        {
            auto pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1413266B0 : Object_14131BAD0
{
    String_1413266B0 tFirst;
    String_1413266B0 tSecond;
};

// 0x00000001413266B0
Object_1413266B0* sub_00000001413266B0(Object_1413266B0* pThis, unsigned int nFlags) noexcept
{
    pThis->~Object_1413266B0();
    if (nFlags & 1)
        operator delete(pThis, sizeof(*pThis));
    return pThis;
}
