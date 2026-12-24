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

extern void* g_0000000141631598[];   // 0x0000000141631598

struct Vec3_00000001402BF420
{
    double x, y, z;
};
extern const Vec3_00000001402BF420 g_00000001415700D8;   // 0x00000001415700D8

struct RefCountBase_00000001402BF420
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    RefCountBase_00000001402BF420() : nUses(1), nWeaks(1) {}
};

// A make_shared control block from the default allocator, holding the value in place.
struct RefCountObj_00000001402BF420 : RefCountBase_00000001402BF420
{
    union
    {
        Vec3_00000001402BF420 tValue;       // 0x10
    };
    RefCountObj_00000001402BF420()
    {
        pVtbl = g_0000000141631598;
        new (&tValue) Vec3_00000001402BF420(g_00000001415700D8);
    }
    ~RefCountObj_00000001402BF420() {}
};

struct SharedPtr_00000001402BF420
{
    Vec3_00000001402BF420* pValue;
    RefCountObj_00000001402BF420* pRep;
};

struct Factory_00000001402BF420
{
    SharedPtr_00000001402BF420 Make();
};

// Makes a shared zero vector.
// 0x00000001402BF420
SharedPtr_00000001402BF420 Factory_00000001402BF420::Make()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_00000001402BF420), 0x10);
    RefCountObj_00000001402BF420* pRep = pMemory ? new (pMemory) RefCountObj_00000001402BF420() : 0;
    SharedPtr_00000001402BF420 tResult;
    tResult.pValue = &pRep->tValue;
    tResult.pRep = pRep;
    return tResult;
}
