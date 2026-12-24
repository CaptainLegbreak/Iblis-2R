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

struct Source_140C8DB30;

// The object the shared pointer holds.
struct Payload_140C8DB30
{
    char aData[0x30];

    Payload_140C8DB30(Source_140C8DB30* pSource);   // 0x0000000140C8DE00
};

// The shared pointer's reference counts.
struct RefCount_140C8DB30
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_140C8DB30(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};

// The shared pointer's control block with the object in place.
struct Control_140C8DB30 : RefCount_140C8DB30
{
    Payload_140C8DB30 tObject;              // 0x10

    __forceinline Control_140C8DB30(Source_140C8DB30* pSource) : RefCount_140C8DB30(g_0000000141645AF8), tObject(pSource) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A shared pointer: the object and its control block.
struct Shared_140C8DB30
{
    Payload_140C8DB30* pObject;             // 0x00
    Control_140C8DB30* pControl;            // 0x08
};

// An optional shared pointer.
struct OptionalShared_140C8DB30
{
    Shared_140C8DB30 tValue;                // 0x00
    bool bHasValue;                         // 0x10
};

struct Source_140C8DB30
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

    OptionalShared_140C8DB30 sub_0000000140C8DB30();
};


// Makes a shared object from this source, or nothing when the source is off.
// 0x0000000140C8DB30
OptionalShared_140C8DB30 Source_140C8DB30::sub_0000000140C8DB30()
{
    OptionalShared_140C8DB30 tResult;
    if (bEnabled)
    {
        Control_140C8DB30* pControl = new Control_140C8DB30(this);
        Shared_140C8DB30 tShared;
        tShared.pObject = &pControl->tObject;
        tShared.pControl = pControl;
        tResult.bHasValue = true;
        tResult.tValue = tShared;
        return tResult;
    }
    tResult.bHasValue = false;
    return tResult;
}
