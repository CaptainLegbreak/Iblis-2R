// With a controller: opens the panel switcher once an item is held and nothing else is going on, and runs the next waiting
// action.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_140138E00
{
    Initializer_140138E00()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140138E00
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
    virtual void Send(Event_140138E00* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
    char padD8[0xD9 - 0xD8];
    bool bD9;                               // 0xD9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140138E00* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140138E00(Event_140138E00& tEvent, const char* szEvent, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140138E00(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140138E00(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140138E00(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
struct Unit;
struct ItemHolder_140138E00
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x40 - 4];
    Unit* pItem;                            // 0x40
};
struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
class Handler_140138E00
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual bool Run();
};
// An action held in place or, with the low bit set, on the heap.
struct Action_140138E00
{
    Storage_14006E5A0 tStorage;

    Action_140138E00(Storage_14006E5A0* pOther)
    {
        tStorage.aWords[0] = 1;
        sub_000000014006E5A0(&tStorage, pOther);
    }
    ~Action_140138E00()
    {
        if (Handler_140138E00* pHandler = Get())
        {
            pHandler->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(&tStorage));
        }
    }
    Handler_140138E00* Get()
    {
        return (*reinterpret_cast<const unsigned char*>(&tStorage) & 1) ? reinterpret_cast<Handler_140138E00*>(tStorage.aWords[0] & ~1ull)
                                                                        : reinterpret_cast<Handler_140138E00*>(&tStorage);
    }
};
struct Queue_140138E00
{
    Storage_14006E5A0** ppBlocks;           // 0x00
    unsigned long long nBlocks;             // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18

    Storage_14006E5A0* Front() { return &ppBlocks[(nOffset >> 3) & (nBlocks - 1)][nOffset & 7]; }
};
struct State_140138E00
{
    bool bHeld;                             // 0x00
    Queue_140138E00 tQueue;                         // 0x08
};
struct Object_140138CB0
{
    char pad00[0x20];
    void* p20;                              // 0x20
};
Object_140138CB0* sub_0000000140138CB0();   // 0x0000000140138CB0
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
void sub_00000001401396C0(Unit* pItem, bool b);   // 0x00000001401396C0
struct Deque_0000000140089E70;
void sub_0000000140089E70(Deque_0000000140089E70* pQueue);   // 0x0000000140089E70
void sub_00000001405ED370(void* pGroup, bool bShow);   // 0x00000001405ED370
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DD238C;   // 0x0000000141DD238C

__forceinline Unit* HeldItem_140138E00(int nPlayer)
{
    Unit* pUnit = sub_000000014006B290(nPlayer);
    if (pUnit)
    {
        ItemHolder_140138E00* pHolder = static_cast<ItemHolder_140138E00*>(sub_0000000140236970(pUnit));
        if (pHolder && pHolder->nMagic == 0x1020304)
            return pHolder->pItem;
    }
    return nullptr;
}
__forceinline int Blocked_140138E00()
{
    static Initializer_140138E00 s_tInit;
    return *reinterpret_cast<int*>(g_0000000141E9ACD0);
}

// 0x0000000140138E00
void sub_0000000140138E00(State_140138E00* pState)
{
    if (g_0000000141DCF25F)
    {
        if (HeldItem_140138E00(g_PlayerIndex) && !Blocked_140138E00() && g_0000000141E076A8 && g_0000000141E076A8->bD9
            && !sub_0000000140138CB0()->p20 && !g_0000000141DD238C)
        {
            if (pState->bHeld)
                sub_00000001401396C0(HeldItem_140138E00(g_PlayerIndex), false);
            else
            {
                Event_140138E00 tEvent;
                OPEN_PANEL(tEvent, "UISwitcher");
            }
        }
        else
            pState->bHeld = true;
    }
    if (pState->tQueue.nSize)
    {
        Action_140138E00 tAction(pState->tQueue.Front());
        if (tAction.Get()->Run())
        {
            sub_0000000140089E70(reinterpret_cast<Deque_0000000140089E70*>(&pState->tQueue));
            sub_00000001405ED370(g_0000000141E076A8->group, true);
        }
    }
}
