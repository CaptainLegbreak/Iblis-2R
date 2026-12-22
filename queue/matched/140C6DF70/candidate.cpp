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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417320E0[];   // 0x00000001417320E0
void sub_0000000140C21DF0(void* pState, int nState);   // 0x0000000140C21DF0

struct Event_140C6DF70
{
    const void* pVtbl;                      // 0x00
    int nKind;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    unsigned int n28;                       // 0x28
    void* p30;                              // 0x30

    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    explicit Event_140C6DF70(int nKind_) { nKind = nKind_; p10 = nullptr; pVtbl = g_00000001417320E0; p18 = nullptr; p20 = nullptr; n28 = 0; p30 = nullptr; }
};

struct Deletable_140C6DF70
{
    virtual void Delete(int bFree);
};

struct Owner_140C6DF70
{
    unsigned char pad00[0x40];
    Event_140C6DF70* pEvent;                // 0x40
};

// Moves the state on to 2 and replaces the owner's event by a new one of kind 13.
// 0x0000000140C6DF70
void sub_0000000140C6DF70(Owner_140C6DF70* pOwner, void* pState)
{
    sub_0000000140C21DF0(pState, 2);
    Event_140C6DF70* pEvent = new Event_140C6DF70(0xD);
    Event_140C6DF70* pOld = pOwner->pEvent;
    pOwner->pEvent = pEvent;
    if (pOld)
        reinterpret_cast<Deletable_140C6DF70*>(pOld)->Delete(1);
}
