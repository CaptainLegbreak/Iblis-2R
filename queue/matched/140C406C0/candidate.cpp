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

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_0000000141669E28[];   // 0x0000000141669E28

struct Source_140C406C0;

// The object's data: a source handle and a mode.
struct PayloadBase_140C406C0
{
    unsigned long long nSource;             // 0x00
    int nMode;                              // 0x08

    __forceinline PayloadBase_140C406C0(Source_140C406C0* pSource);
};

// The object the shared pointer holds.
struct Payload_140C406C0 : PayloadBase_140C406C0
{
    virtual void Slot00();   // 0x000000014005F160

    __forceinline Payload_140C406C0(Source_140C406C0* pSource);
};

// The shared pointer's reference counts.
struct RefCount_140C406C0
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_140C406C0(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};

// The shared pointer's control block with the object in place.
struct Control_140C406C0 : RefCount_140C406C0
{
    Payload_140C406C0 tObject;              // 0x10

    __forceinline Control_140C406C0(Source_140C406C0* pSource) : RefCount_140C406C0(g_0000000141645AF8), tObject(pSource) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A shared pointer: the object and its control block.
struct Shared_140C406C0
{
    Payload_140C406C0* pObject;             // 0x00
    Control_140C406C0* pControl;            // 0x08
};

// An optional shared pointer.
struct OptionalShared_140C406C0
{
    Shared_140C406C0 tValue;                // 0x00
    bool bHasValue;                         // 0x10
};

struct Source_140C406C0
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

    OptionalShared_140C406C0 sub_0000000140C406C0();
};

__forceinline PayloadBase_140C406C0::PayloadBase_140C406C0(Source_140C406C0* pSource) : nSource(pSource->GetHandle()), nMode(2) {}
__forceinline Payload_140C406C0::Payload_140C406C0(Source_140C406C0* pSource) : PayloadBase_140C406C0(pSource)
{
    nMode = pSource->nMode;
}

// Makes a shared object for this source with its mode, or nothing when the source is off.
// 0x0000000140C406C0
OptionalShared_140C406C0 Source_140C406C0::sub_0000000140C406C0()
{
    OptionalShared_140C406C0 tResult;
    if (bEnabled)
    {
        Control_140C406C0* pControl = new Control_140C406C0(this);
        Shared_140C406C0 tShared;
        tShared.pObject = &pControl->tObject;
        tShared.pControl = pControl;
        tResult.bHasValue = true;
        tResult.tValue = tShared;
        return tResult;
    }
    tResult.bHasValue = false;
    return tResult;
}
