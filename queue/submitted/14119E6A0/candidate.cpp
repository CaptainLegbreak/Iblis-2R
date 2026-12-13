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

extern const char g_00000001417CE6A8[];   // 0x00000001417CE6A8

struct sub_000000014119E6A0_Object
{
    const void* pVtbl;   // 0x00
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    int n30;

    sub_000000014119E6A0_Object()
        : pVtbl(g_00000001417CE6A8), p08(0)
    {
        p20 = 0;
        p28 = 0;
        n30 = 0;
        p10 = 0;
        p18 = 0;
    }
    // The class's allocation through the default allocator; it returns null on failure.
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// Creates the object in memory from the default allocator (a factory's create).
// 0x000000014119E6A0
sub_000000014119E6A0_Object* sub_000000014119E6A0()
{
    return new sub_000000014119E6A0_Object;
}
