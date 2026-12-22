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

extern const char g_0000000141810198[];   // 0x0000000141810198

struct Value_14141BF50
{
    void** pVtable;     // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20

    Value_14141BF50() : pVtable((void**)g_0000000141810198), p08(0), p10(0), p18(0), p20(0) {}
};

struct Owner_14141BF50
{
    char pad0[0x20];
    Value_14141BF50* pValue;    // 0x20, the one-of's storage
    int nCase;                  // 0x28
};

// Switches the one-of to case 3, creating its value the first time, and returns it.
// 0x000000014141BF50
Value_14141BF50* sub_000000014141BF50(Owner_14141BF50* pThis)
{
    if (pThis->nCase != 3)
    {
        pThis->nCase = 3;
        void* pMemory = GetAllocator()->Allocate(sizeof(Value_14141BF50), 0x10);
        pThis->pValue = pMemory ? new (pMemory) Value_14141BF50() : 0;
    }
    return pThis->pValue;
}
