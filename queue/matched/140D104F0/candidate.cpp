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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417320F0[];   // 0x00000001417320F0

struct Source_140D104F0;

// The object the shared pointer holds.
struct Payload_140D104F0
{
    char aData[0x38];

    Payload_140D104F0(Source_140D104F0* pSource);   // 0x0000000140D107D0
};

// The shared pointer's reference counts.
struct RefCount_140D104F0
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_140D104F0(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};

// The shared pointer's control block with the object in place.
struct Control_140D104F0 : RefCount_140D104F0
{
    Payload_140D104F0 tObject;              // 0x10

    __forceinline Control_140D104F0(Source_140D104F0* pSource) : RefCount_140D104F0(g_00000001417320F0), tObject(pSource) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A shared pointer: the object and its control block.
struct Shared_140D104F0
{
    Payload_140D104F0* pObject;             // 0x00
    Control_140D104F0* pControl;            // 0x08
};

// An optional shared pointer.
struct OptionalShared_140D104F0
{
    Shared_140D104F0 tValue;                // 0x00
    bool bHasValue;                         // 0x10
};

struct Source_140D104F0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual unsigned long long GetHandle();
    char unk0x08[0x50 - 0x08];
    bool bEnabled;                          // 0x50

    OptionalShared_140D104F0 sub_0000000140D104F0();
};


// Makes a shared object from this source, or nothing when the source is off.
// 0x0000000140D104F0
OptionalShared_140D104F0 Source_140D104F0::sub_0000000140D104F0()
{
    OptionalShared_140D104F0 tResult;
    if (bEnabled)
    {
        Control_140D104F0* pControl = new Control_140D104F0(this);
        Shared_140D104F0 tShared;
        tShared.pObject = &pControl->tObject;
        tShared.pControl = pControl;
        tResult.bHasValue = true;
        tResult.tValue = tShared;
        return tResult;
    }
    tResult.bHasValue = false;
    return tResult;
}
