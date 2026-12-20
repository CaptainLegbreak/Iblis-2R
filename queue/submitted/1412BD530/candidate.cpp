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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};

extern Deletable_0000000140714120* g_0000000141E10558;   // 0x0000000141E10558
extern Deletable_0000000140714120* g_0000000141F67EB8;   // 0x0000000141F67EB8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140714120* g_0000000141E10540;   // 0x0000000141E10540
extern Deletable_0000000140714120* g_0000000141F67EB0;   // 0x0000000141F67EB0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern void* g_0000000141E10550;   // 0x0000000141E10550
extern void* g_0000000141E10548;   // 0x0000000141E10548

// Deletes four global objects and frees two global buffers (the globals are left as they are).
// 0x00000001412BD530
void sub_00000001412BD530()
{
    delete g_0000000141E10558;
    delete g_0000000141F67EB8;
    delete g_0000000141E10540;
    delete g_0000000141F67EB0;
    IAllocator* pAllocator = GetAllocator();
    if (g_0000000141E10550 != nullptr)
        pAllocator->Free(g_0000000141E10550);
    pAllocator = GetAllocator();
    if (g_0000000141E10548 != nullptr)
        pAllocator->Free(g_0000000141E10548);
}
