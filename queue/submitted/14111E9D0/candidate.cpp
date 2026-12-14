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

extern const char g_00000001417E69F8[];   // 0x00000001417E69F8

struct Value_14111E9D0
{
    void** pVtable;     // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20
    int n28;            // 0x28
    void* p30;          // 0x30
    bool b38;           // 0x38

    Value_14111E9D0() : pVtable((void**)g_00000001417E69F8), p08(0), p18(0), p20(0), n28(0)
    {
        p10 = 0;
        p30 = 0;
        b38 = false;
    }
};

struct Owner_14111E9D0
{
    char pad0[0x10];
    unsigned aHasBits[1];       // 0x10
    int nCachedSize;            // 0x14
    Value_14111E9D0* pValue;    // 0x18
};

// Marks the field present and creates its value on first use.
// 0x000000014111E9D0
Value_14111E9D0* sub_000000014111E9D0(Owner_14111E9D0* pThis)
{
    pThis->aHasBits[0] |= 1;
    if (!pThis->pValue)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Value_14111E9D0), 0x10);
        pThis->pValue = pMemory ? new (pMemory) Value_14111E9D0() : 0;
    }
    return pThis->pValue;
}
