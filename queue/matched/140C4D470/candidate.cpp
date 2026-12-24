// Makes a shared 0x18-byte record for this owner (make_shared: control block and object in one allocation): the
// record keeps the owner's id from its 12th virtual and the configured value at 0x190 (-1 when absent or unset).
// Returns the shared pointer and true.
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Config_140C4D470
{
    char unk0x00[0x118];
    int nValue;                     // 0x118
    bool bHasValue;                 // 0x11C
};

struct Owner_140C4D470
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A();
    virtual void* GetId();          // 0x58
    char unk0x08[0x190 - 0x08];
    Config_140C4D470* pConfig;      // 0x190

    struct Result_140C4D470 Create();
};

extern const char g_0000000141669E28[];   // 0x0000000141669E28

struct Record_140C4D470
{
    const void* pVtbl;              // 0x00
    void* pId;                      // 0x08
    int nValue;                     // 0x10

    Record_140C4D470(Owner_140C4D470* pOwner)
    {
        pId = pOwner->GetId();
        pVtbl = g_0000000141669E28;
        nValue = -1;
        if (Config_140C4D470* pConfig = pOwner->pConfig)
        {
            int n = -1;
            if (pConfig->bHasValue)
                n = pConfig->nValue;
            nValue = n;
        }
    }
};

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct RefCountObj_140C4D470
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Record_140C4D470 tObject; };   // 0x10

    RefCountObj_140C4D470(Owner_140C4D470* pOwner)
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        tObject.Record_140C4D470::Record_140C4D470(pOwner);
    }
};

struct Result_140C4D470
{
    Record_140C4D470* pObject;
    RefCountObj_140C4D470* pRep;
    bool bOk;
};

// 0x0000000140C4D470
Result_140C4D470 Owner_140C4D470::Create()
{
    void* pMemory = GetAllocator()->Allocate(0x28, 0x10);
    RefCountObj_140C4D470* pRep = new (pMemory) RefCountObj_140C4D470(this);
    Result_140C4D470 tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRep = pRep;
    tResult.bOk = true;
    return tResult;
}
