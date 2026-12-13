// Creates an object of the 0x1417DA2A8 class through the default allocator (0x30 bytes, 16-byte aligned): its four
// pointers start null and the int at +0x28 starts at 1. Returns null when the allocation fails.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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
extern const char g_00000001417DA2A8[];   // 0x00000001417DA2A8

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_1411E6910
{
    const void* pVtbl;
    void* apUnk08[4];
    int nUnk28;                                 // 0x28

    static void* operator new(unsigned long long nSize) throw()
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
    Object_1411E6910()
    {
        pVtbl = g_00000001417DA2A8;
        apUnk08[0] = nullptr;
        apUnk08[1] = nullptr;
        apUnk08[2] = nullptr;
        apUnk08[3] = nullptr;
        nUnk28 = 1;
    }
};

// 0x00000001411E6910
Object_1411E6910* sub_00000001411E6910()
{
    return new Object_1411E6910;
}
