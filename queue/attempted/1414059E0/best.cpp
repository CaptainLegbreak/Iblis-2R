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

extern const char g_00000001417320F0[];   // 0x00000001417320F0  (control block vtable)
extern const char g_000000014180BB18[];   // 0x000000014180BB18  (object vtable)

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

struct Object_00000001414059E0
{
    const void* pVtbl;                      // 0x00
    InlineString16 tName;                   // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int n48;                                // 0x48

    Object_00000001414059E0() : pVtbl(g_000000014180BB18)
    {
        p30 = 0;
        p38 = 0;
        p40 = 0;
        n48 = 0;
    }
};

struct ControlBlock_00000001414059E0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    union
    {
        Object_00000001414059E0 tObject;    // 0x10
    };

    ControlBlock_00000001414059E0() : nUses(1), nWeaks(1)
    {
        pVtbl = g_00000001417320F0;
        new (&tObject) Object_00000001414059E0();
    }
    ~ControlBlock_00000001414059E0() {}
};

struct SharedPtr_00000001414059E0
{
    Object_00000001414059E0* pObject;       // 0x00
    ControlBlock_00000001414059E0* pControl;  // 0x08
};

// make_shared for the object: one block from the default allocator holds the reference counts and the object.
// 0x00000001414059E0
SharedPtr_00000001414059E0* sub_00000001414059E0(SharedPtr_00000001414059E0* pOut)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(ControlBlock_00000001414059E0), 0x10);
    ControlBlock_00000001414059E0* pControl = pMemory ? new (pMemory) ControlBlock_00000001414059E0() : static_cast<ControlBlock_00000001414059E0*>(pMemory);
    pOut->pControl = pControl;
    pOut->pObject = &pControl->tObject;
    return pOut;
}
