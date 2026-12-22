struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern const char g_0000000141791858[];   // 0x0000000141791858

// A text buffer with its storage inline; the top bit of the capacity word marks it as not owned.
struct Text_140C73660
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0xA00];                    // 0x18

    Text_140C73660() : pData(aInline), nSize(0), nCapacity(0x8000000000000014ull) {}
};

struct IState_140C73660
{
    virtual void* DeleteThis(unsigned int nFlags);
};

struct State_140C73660
{
    const void* pVtbl;                      // 0x000
    int nKind;                              // 0x008
    void* p10;                              // 0x010
    void* p18;                              // 0x018
    void* p20;                              // 0x020
    int n28;                                // 0x028
    Text_140C73660 tText;                   // 0x030
    void* pA48;                             // 0xA48
    bool bA50;                              // 0xA50
    bool bA51;                              // 0xA51
    alignas(8) bool bA58;                              // 0xA58
    alignas(8) int nA60;                               // 0xA60

    State_140C73660() : pVtbl(g_0000000141791858), nKind(0x12), p10(0), p18(0), p20(0), n28(0), pA48(0), bA50(0), bA51(0), bA58(0), nA60(-1) {}
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct OptionalInt_140C1D290
{
    int nValue;      // +0x0C in the record
    bool bHas;       // +0x10
};

namespace {
struct Record_140C1D290
{
    unsigned long long nId;          // +0x00
    bool bFirst;                     // +0x08
    bool bSecond;                    // +0x09
    OptionalInt_140C1D290 tValue;    // +0x0C

    Record_140C1D290& operator=(const Record_140C1D290& other);
};
}

// non-original: defined here because the link knew which registers it leaves alone.
// 0x0000000140C1D290
__declspec(noinline) Record_140C1D290& Record_140C1D290::operator=(const Record_140C1D290& other)
{
    nId = other.nId;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    bFirst = other.bFirst;
    bSecond = other.bSecond;
    struct { OptionalInt_140C1D290 t; long long nPad; } tWide;
    OptionalInt_140C1D290& tCopy = tWide.t;
    tCopy.bHas = other.tValue.bHas;
    if (tCopy.bHas)
        tCopy.nValue = other.tValue.nValue;
    if (tCopy.bHas)
    {
        if (tValue.bHas)
        {
            tValue.nValue = tCopy.nValue;
            return *this;
        }
    }
    if (tCopy.bHas)
    {
        tValue.nValue = tCopy.nValue;
        tValue.bHas = true;
    }
    else if (tValue.bHas)
        tValue.bHas = false;
    return *this;
}

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Settings_140C73660
{
    char unk0x00[0x40];
    Record_140C1D290 tRecord;               // 0x40
    char unk0x58[0x08];
    void* p60;                              // 0x60
};

struct Owner_140C73660
{
    char a00[0x08];
    Settings_140C73660* pSettings;          // 0x08
    char a10[0x30];
    IState_140C73660* pState;               // 0x40
};

// Starts a new state: replaces the owner's state with a fresh one and clears the counter.
// 0x0000000140C73660
void sub_0000000140C73660(Owner_140C73660* pThis)
{
    void* pMemory = GetAllocator()->Alloc(sizeof(State_140C73660), 0x10);
    State_140C73660* pState = pMemory ? new (pMemory) State_140C73660 : nullptr;
    IState_140C73660* pOld = pThis->pState;
    pThis->pState = (IState_140C73660*)pState;
    if (pOld)
        pOld->DeleteThis(1);
    if (Settings_140C73660* pSettings = pThis->pSettings)
    {
        char* pRegistry = reinterpret_cast<char*>(sub_0000000140C062C0());
        void* p60 = pSettings->p60;
        *reinterpret_cast<Record_140C1D290*>(pRegistry + 0x522008) = pSettings->tRecord;
        *reinterpret_cast<void**>(pRegistry + 0x522020) = p60;
    }
}
