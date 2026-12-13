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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
extern void* g_00000001417E1778[];   // 0x00000001417E1778

struct Object_14122A130
{
    void** pVtbl;           // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    void* pThird;           // 0x18

    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Alloc(nSize, 0x10);
    }

    Object_14122A130()
    {
        pVtbl = g_00000001417E1778;
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
    }
};

// 0x000000014122A130
Object_14122A130* sub_000000014122A130()
{
    return new Object_14122A130;
}
