struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Deletable_1412BF2D0
{
    virtual ~Deletable_1412BF2D0();
};

extern Deletable_1412BF2D0* g_0000000141E10560;   // 0x0000000141E103F8
extern Deletable_1412BF2D0* g_0000000141F67EC0;   // 0x0000000141F67BA0
// iblis: differs the body deletes it through slot 0 with 1, so it points to an object with a virtual destructor
extern void* g_0000000141E10568;   // 0x0000000141E103F0

// Deletes the two singletons, then frees the buffer through the default allocator.
// 0x00000001412966F0
void sub_00000001412966F0()
{
    delete g_0000000141E10560;
    delete g_0000000141F67EC0;
    IAllocator* pAllocator = GetAllocator();
    if (g_0000000141E10568)
        pAllocator->Free(g_0000000141E10568);
}
