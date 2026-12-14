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

extern void* g_00000001417F0ED0[];   // 0x00000001417F0ED0

struct Value_1411B4BC0
{
    void** pVtable;                 // 0x00
    void* volatile p08;             // 0x08
    void* volatile p10;             // 0x10
    volatile short n18;             // 0x18

    Value_1411B4BC0()
    {
        p08 = nullptr;
        pVtable = g_00000001417F0ED0;
        p10 = nullptr;
        n18 = 0;
    }
};

struct Owner_1411B4BC0
{
    char pad0[0x10];
    unsigned aHasBits[1];       // 0x10
    int nCachedSize;            // 0x14
    char pad18[0x8];
    Value_1411B4BC0* pValue;    // 0x20
};

// Marks the field present and creates its value on first use.
// 0x00000001411B4BC0
Value_1411B4BC0* sub_00000001411B4BC0(Owner_1411B4BC0* pThis)
{
    pThis->aHasBits[0] |= 2;
    if (!pThis->pValue)
    {
        Value_1411B4BC0* pValue = static_cast<Value_1411B4BC0*>(GetAllocator()->Allocate(sizeof(Value_1411B4BC0), 0x10));
        if (pValue)
            new (pValue) Value_1411B4BC0();
        pThis->pValue = pValue;
    }
    return pThis->pValue;
}
