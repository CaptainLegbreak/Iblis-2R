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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Config_140CC8680
{
    char unk0x00[0x118];
    int nValue;                     // 0x118
    bool bHasValue;                 // 0x11C
};

struct Owner_140CC8680
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A();
    virtual void* GetId();          // 0x58
    char unk0x08[0x190 - 0x08];
    Config_140CC8680* pConfig;      // 0x190

    struct Result_140CC8680 Create();
};

extern const char g_0000000141756F50[];   // 0x0000000141756F50

struct Record_140CC8680
{
    const void* pVtbl;              // 0x00
    void* pId;                      // 0x08
    int nValue;                     // 0x10

    Record_140CC8680(Owner_140CC8680* pOwner)
    {
        pId = pOwner->GetId();
        pVtbl = g_0000000141756F50;
        nValue = -1;
        if (Config_140CC8680* pConfig = pOwner->pConfig)
        {
            int n = -1;
            if (pConfig->bHasValue)
                n = pConfig->nValue;
            nValue = n;
        }
    }
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct RefCountObj_140CC8680
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Record_140CC8680 tObject; };   // 0x10

    RefCountObj_140CC8680(Owner_140CC8680* pOwner)
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Record_140CC8680::Record_140CC8680(pOwner);
    }
};

struct Result_140CC8680
{
    Record_140CC8680* pObject;
    RefCountObj_140CC8680* pRep;
    bool bOk;
};

// 0x0000000140CC8680
Result_140CC8680 Owner_140CC8680::Create()
{
    void* pMemory = GetAllocator()->Allocate(0x28, 0x10);
    RefCountObj_140CC8680* pRep = new (pMemory) RefCountObj_140CC8680(this);
    Result_140CC8680 tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRep = pRep;
    tResult.bOk = true;
    return tResult;
}
