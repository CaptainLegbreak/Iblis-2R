struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern const char g_00000001416A4110[];   // 0x00000001416A4110

// A text buffer with its storage inline; the top bit of the capacity word marks it as not owned.
struct Text_140BF5F90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0xA00];                    // 0x18

    Text_140BF5F90() : pData(aInline), nSize(0), nCapacity(0x8000000000000014ull) {}
};

struct IState_140BF5F90
{
    virtual void* DeleteThis(unsigned int nFlags);
};

struct State_140BF5F90
{
    const void* pVtbl;                      // 0x000
    int nKind;                              // 0x008
    void* p10;                              // 0x010
    void* p18;                              // 0x018
    void* p20;                              // 0x020
    int n28;                                // 0x028
    Text_140BF5F90 tText;                   // 0x030
    void* pA48;                             // 0xA48
    void* pA50;                             // 0xA50

    State_140BF5F90() : pVtbl(g_00000001416A4110), nKind(0x13), p10(0), p18(0), p20(0), n28(0), pA48(0), pA50(0) {}
};

struct Owner_140BF5F90
{
    char a00[0x40];
    IState_140BF5F90* pState;               // 0x40
    bool bBusy;                             // 0x48
    char a49[0x07];
    int n50;                                // 0x50
};

// Starts a new state: replaces the owner's state with a fresh one and clears the counter.
// 0x0000000140BF5F90
void sub_0000000140BF5F90(Owner_140BF5F90* pThis)
{
    pThis->bBusy = true;
    void* pMemory = GetAllocator()->Alloc(sizeof(State_140BF5F90), 0x10);
    State_140BF5F90* pState = pMemory ? new (pMemory) State_140BF5F90 : nullptr;
    IState_140BF5F90* pOld = pThis->pState;
    pThis->pState = (IState_140BF5F90*)pState;
    if (pOld)
        pOld->DeleteThis(1);
    pThis->n50 = 0;
}
