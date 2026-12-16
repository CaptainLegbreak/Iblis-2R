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

extern const char g_00000001417CE390[];   // 0x00000001417CE390

struct Value_1411DC540
{
    void** pVtable;     // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20

    Value_1411DC540() : pVtable((void**)g_00000001417CE390), p08(0), p10(0), p18(0), p20(0) {}
};

struct Owner_1411DC540
{
    char pad0[0x10];
    unsigned aHasBits[1];       // 0x10
    int nCachedSize;            // 0x14
    char pad18[0x10];
    Value_1411DC540* pValue;    // 0x28
};

// Marks the field present and creates its value on first use.
// 0x00000001411DC540
Value_1411DC540* sub_00000001411DC540(Owner_1411DC540* pThis)
{
    pThis->aHasBits[0] |= 0x4;
    if (!pThis->pValue)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Value_1411DC540), 0x10);
        pThis->pValue = pMemory ? new (pMemory) Value_1411DC540() : 0;
    }
    return pThis->pValue;
}
