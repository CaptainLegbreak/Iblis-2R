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

extern const char g_0000000141645A60[];   // 0x0000000141645A60
void sub_0000000140BA7120(void* pState, int nState);   // 0x0000000140BA7120

struct Event_140BF9460
{
    const void* pVtbl;                      // 0x00
    int nKind;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    unsigned int n28;                       // 0x28
    void* p30;                              // 0x30

    static void* operator new(unsigned long long nSize) noexcept
{
    return GetAllocator()->Allocate(nSize, 0x10);
}
    explicit Event_140BF9460(int nKind_)
{
    nKind = nKind_;
    p10 = nullptr;
    pVtbl = g_0000000141645A60;
    p18 = nullptr;
    p20 = nullptr;
    n28 = 0;
    p30 = nullptr;
}
};

struct Deletable_140BF9460
{
    virtual void Delete(int bFree);
};

struct Owner_140BF9460
{
    unsigned char pad00[0x40];
    Event_140BF9460* pEvent;                // 0x40
    bool bActive;                           // 0x48
};

// Marks the owner active, moves the state on to 2 and replaces the owner's event by a new one of kind 10.
// 0x0000000140BF9460
void sub_0000000140BF9460(Owner_140BF9460* pOwner, void* pState)
{
    pOwner->bActive = true;
    sub_0000000140BA7120(pState, 2);
    Event_140BF9460* pEvent = new Event_140BF9460(9);
    Event_140BF9460* pOld = pOwner->pEvent;
    pOwner->pEvent = pEvent;
    if (pOld)
        reinterpret_cast<Deletable_140BF9460*>(pOld)->Delete(1);
}
