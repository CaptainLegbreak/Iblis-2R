typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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

extern const char g_00000001417232D8[];   // 0x00000001417232D8

struct Value_14138D130
{
    void** pVtable;     // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20

    Value_14138D130() : pVtable((void**)g_00000001417232D8), p08(0), p10(0), p18(0), p20(0) {}
};

struct Owner_14138D130
{
    char pad0[0x20];
    Value_14138D130* pValue;    // 0x20, the one-of's storage
    int nCase;                  // 0x28
};

// Switches the one-of to case 3, creating its value the first time, and returns it.
// 0x000000014138D130
Value_14138D130* sub_000000014138D130(Owner_14138D130* pThis)
{
    if (pThis->nCase != 3)
    {
        pThis->nCase = 3;
        void* pMemory = GetAllocator()->Allocate(sizeof(Value_14138D130), 0x10);
        pThis->pValue = pMemory ? new (pMemory) Value_14138D130() : 0;
    }
    return pThis->pValue;
}
