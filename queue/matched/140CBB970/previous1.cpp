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

extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_0000000141756F50[];   // 0x0000000141756F50

struct Source_140CBB970;

// The object's data: a source handle and a mode.
struct PayloadBase_140CBB970
{
    unsigned long long nSource;             // 0x00
    int nMode;                              // 0x08

    __forceinline PayloadBase_140CBB970(Source_140CBB970* pSource);
};

// The object the shared pointer holds.
struct Payload_140CBB970 : PayloadBase_140CBB970
{
    virtual void Slot00();   // 0x000000014005F380

    __forceinline Payload_140CBB970(Source_140CBB970* pSource);
};

// The shared pointer's reference counts.
struct RefCount_140CBB970
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_140CBB970(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};

// The shared pointer's control block with the object in place.
struct Control_140CBB970 : RefCount_140CBB970
{
    Payload_140CBB970 tObject;              // 0x10

    __forceinline Control_140CBB970(Source_140CBB970* pSource) : RefCount_140CBB970(g_00000001417320F0), tObject(pSource) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A shared pointer: the object and its control block.
struct Shared_140CBB970
{
    Payload_140CBB970* pObject;             // 0x00
    Control_140CBB970* pControl;            // 0x08
};

// An optional shared pointer.
struct OptionalShared_140CBB970
{
    Shared_140CBB970 tValue;                // 0x00
    bool bHasValue;                         // 0x10
};

struct Source_140CBB970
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
    char unk0x51[0x16C - 0x51];
    int nMode;                              // 0x16C

    OptionalShared_140CBB970 sub_0000000140CBB970();
};

__forceinline PayloadBase_140CBB970::PayloadBase_140CBB970(Source_140CBB970* pSource) : nSource(pSource->GetHandle()), nMode(2) {}
__forceinline Payload_140CBB970::Payload_140CBB970(Source_140CBB970* pSource) : PayloadBase_140CBB970(pSource)
{
    nMode = pSource->nMode;
}

// Makes a shared object for this source with its mode, or nothing when the source is off.
// 0x0000000140CBB970
OptionalShared_140CBB970 Source_140CBB970::sub_0000000140CBB970()
{
    OptionalShared_140CBB970 tResult;
    if (bEnabled)
    {
        Control_140CBB970* pControl = new Control_140CBB970(this);
        Shared_140CBB970 tShared;
        tShared.pObject = &pControl->tObject;
        tShared.pControl = pControl;
        tResult.bHasValue = true;
        tResult.tValue = tShared;
        return tResult;
    }
    tResult.bHasValue = false;
    return tResult;
}
