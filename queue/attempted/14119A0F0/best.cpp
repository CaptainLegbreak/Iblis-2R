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

extern void* g_00000001417CEAF0[];   // 0x00000001417CEAF0

struct Value_14119A0F0
{
    void** pVtable;                 // 0x00
    void* volatile p08;             // 0x08
    void* volatile p10;             // 0x10
    volatile short n18;             // 0x18

    Value_14119A0F0()
    {
        p08 = nullptr;
        pVtable = g_00000001417CEAF0;
        p10 = nullptr;
        n18 = 0;
    }
};

struct Owner_14119A0F0
{
    char pad0[0x10];
    unsigned aHasBits[1];       // 0x10
    int nCachedSize;            // 0x14
    char pad18[0x20];
    Value_14119A0F0* pValue;    // 0x38
};

// Marks the field present and creates its value on first use.
// 0x000000014119A0F0
Value_14119A0F0* sub_000000014119A0F0(Owner_14119A0F0* pThis)
{
    pThis->aHasBits[0] |= 0x10;
    if (!pThis->pValue)
    {
        Value_14119A0F0* pValue = static_cast<Value_14119A0F0*>(GetAllocator()->Allocate(sizeof(Value_14119A0F0), 0x10));
        if (pValue)
            new (pValue) Value_14119A0F0();
        pThis->pValue = pValue;
    }
    return pThis->pValue;
}
