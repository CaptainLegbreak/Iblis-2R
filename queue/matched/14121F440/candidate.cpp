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

extern const char g_00000001416E58A8[];   // 0x00000001416E58A8

struct Value_14121F440
{
    void** pVtable;     // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20

    Value_14121F440() : pVtable((void**)g_00000001416E58A8), p08(0), p10(0), p18(0), p20(0) {}
};

struct Owner_14121F440
{
    char pad0[0x38];
    unsigned aHasBits[1];       // 0x38
    int nCachedSize;            // 0x3C
    char pad40[0x10];
    Value_14121F440* pValue;    // 0x50
};

// Marks the field present and creates its value on first use.
// 0x000000014121F440
Value_14121F440* sub_000000014121F440(Owner_14121F440* pThis)
{
    pThis->aHasBits[0] |= 0x4;
    if (!pThis->pValue)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Value_14121F440), 0x10);
        pThis->pValue = pMemory ? new (pMemory) Value_14121F440() : 0;
    }
    return pThis->pValue;
}
