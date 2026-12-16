typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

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

extern void* g_000000014171D658[];   // 0x000000014171D658

struct Vec3_0000000140308010
{
    double x, y, z;
};
extern const Vec3_0000000140308010 g_000000014163DCD8;   // 0x000000014163DCD8

struct RefCountBase_0000000140308010
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    RefCountBase_0000000140308010() : nUses(1), nWeaks(1) {}
};

// A make_shared control block from the default allocator, holding the value in place.
struct RefCountObj_0000000140308010 : RefCountBase_0000000140308010
{
    union
    {
        Vec3_0000000140308010 tValue;       // 0x10
    };
    RefCountObj_0000000140308010()
    {
        pVtbl = g_000000014171D658;
        new (&tValue) Vec3_0000000140308010(g_000000014163DCD8);
    }
    ~RefCountObj_0000000140308010() {}
};

struct SharedPtr_0000000140308010
{
    Vec3_0000000140308010* pValue;
    RefCountObj_0000000140308010* pRep;
};

struct Factory_0000000140308010
{
    SharedPtr_0000000140308010 Make();
};

// Makes a shared zero vector.
// 0x0000000140308010
SharedPtr_0000000140308010 Factory_0000000140308010::Make()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_0000000140308010), 0x10);
    RefCountObj_0000000140308010* pRep = pMemory ? new (pMemory) RefCountObj_0000000140308010() : 0;
    SharedPtr_0000000140308010 tResult;
    tResult.pValue = &pRep->tValue;
    tResult.pRep = pRep;
    return tResult;
}
