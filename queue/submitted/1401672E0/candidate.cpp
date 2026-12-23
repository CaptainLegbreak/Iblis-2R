// With a controller: opens the panel switcher once an item is held and nothing else is going on, and runs the next waiting
// action.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_1401672E0
{
    Initializer_1401672E0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_1401672E0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401672E0* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
    char padD8[0xD9 - 0xD8];
    bool bD9;                               // 0xD9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_1401672E0* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_1401672E0(Event_1401672E0& tEvent, const char* szEvent, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_1401672E0(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_1401672E0(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_1401672E0(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
struct Unit;
struct ItemHolder_1401672E0
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x40 - 4];
    Unit* pItem;                            // 0x40
};
struct Storage_1400781C0
{
    unsigned long long aWords[5];
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
class Handler_1401672E0
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual bool Run();
};
// An action held in place or, with the low bit set, on the heap.
struct Action_1401672E0
{
    Storage_1400781C0 tStorage;

    Action_1401672E0(Storage_1400781C0* pOther)
    {
        tStorage.aWords[0] = 1;
        sub_00000001400781C0(&tStorage, pOther);
    }
    ~Action_1401672E0()
    {
        if (Handler_1401672E0* pHandler = Get())
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(&tStorage));
        }
    }
    Handler_1401672E0* Get()
    {
        return (*reinterpret_cast<const unsigned char*>(&tStorage) & 1) ? reinterpret_cast<Handler_1401672E0*>(tStorage.aWords[0] & ~1ull)
                                                                        : reinterpret_cast<Handler_1401672E0*>(&tStorage);
    }
};
struct Queue_1401672E0
{
    Storage_1400781C0** ppBlocks;           // 0x00
    unsigned long long nBlocks;             // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18

    Storage_1400781C0* Front() { return &ppBlocks[(nOffset >> 3) & (nBlocks - 1)][nOffset & 7]; }
};
struct State_1401672E0
{
    bool bHeld;                             // 0x00
    Queue_1401672E0 tQueue;                         // 0x08
};
struct Object_140167190
{
    char pad00[0x20];
    void* p20;                              // 0x20
};
Object_140167190* sub_0000000140167190();   // 0x0000000140167190
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
void sub_0000000140167BE0(Unit* pItem, bool b);   // 0x0000000140167BE0
struct Deque_000000014009A570;
void sub_000000014009A570(Deque_000000014009A570* pQueue);   // 0x000000014009A570
void sub_000000014065CCD0(void* pGroup, bool bShow);   // 0x000000014065CCD0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EC1664;   // 0x0000000141EC1664

__forceinline Unit* HeldItem_1401672E0(int nPlayer)
{
    Unit* pUnit = sub_0000000140073B10(nPlayer);
    if (pUnit)
    {
        ItemHolder_1401672E0* pHolder = static_cast<ItemHolder_1401672E0*>(sub_000000014027D6D0(pUnit));
        if (pHolder && pHolder->nMagic == 0x1020304)
            return pHolder->pItem;
    }
    return nullptr;
}
__forceinline int Blocked_1401672E0()
{
    static Initializer_1401672E0 s_tInit;
    return *reinterpret_cast<int*>(g_0000000141F8A0E0);
}

// 0x00000001401672E0
void sub_00000001401672E0(State_1401672E0* pState)
{
    if (g_0000000141EBE4B7)
    {
        if (HeldItem_1401672E0(g_PlayerIndex) && !Blocked_1401672E0() && g_0000000141EF6910 && g_0000000141EF6910->bD9
            && !sub_0000000140167190()->p20 && !g_0000000141EC1664)
        {
            if (pState->bHeld)
                sub_0000000140167BE0(HeldItem_1401672E0(g_PlayerIndex), false);
            else
            {
                Event_1401672E0 tEvent;
                OPEN_PANEL(tEvent, "UISwitcher");
            }
        }
        else
            pState->bHeld = true;
    }
    if (pState->tQueue.nSize)
    {
        Action_1401672E0 tAction(pState->tQueue.Front());
        if (tAction.Get()->Run())
        {
            sub_000000014009A570(reinterpret_cast<Deque_000000014009A570*>(&pState->tQueue));
            sub_000000014065CCD0(g_0000000141EF6910->group, true);
        }
    }
}
