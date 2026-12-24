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

struct Source_140623310;

// The object the shared pointer holds.
struct Payload_140623310
{
    char aData[0xD0];

    Payload_140623310(Source_140623310* pSource);   // 0x0000000140623630
};

// The shared pointer's reference counts.
struct RefCount_140623310
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_140623310(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};

// The shared pointer's control block with the object in place.
struct Control_140623310 : RefCount_140623310
{
    Payload_140623310 tObject;              // 0x10

    __forceinline Control_140623310(Source_140623310* pSource) : RefCount_140623310(g_0000000141645AF8), tObject(pSource) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A shared pointer: the object and its control block.
struct Shared_140623310
{
    Payload_140623310* pObject;             // 0x00
    Control_140623310* pControl;            // 0x08
};

// An optional shared pointer.
struct OptionalShared_140623310
{
    Shared_140623310 tValue;                // 0x00
    bool bHasValue;                         // 0x10
};

struct Source_140623310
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

    OptionalShared_140623310 sub_0000000140623310();
};


// Makes a shared object from this source, or nothing when the source is off.
// 0x0000000140623310
OptionalShared_140623310 Source_140623310::sub_0000000140623310()
{
    OptionalShared_140623310 tResult;
    if (bEnabled)
    {
        Control_140623310* pControl = new Control_140623310(this);
        Shared_140623310 tShared;
        tShared.pObject = &pControl->tObject;
        tShared.pControl = pControl;
        tResult.bHasValue = true;
        tResult.tValue = tShared;
        return tResult;
    }
    tResult.bHasValue = false;
    return tResult;
}
