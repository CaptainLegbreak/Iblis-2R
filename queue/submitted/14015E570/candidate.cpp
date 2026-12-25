// Leaves the talk with a character: frees the talk's data and its dialog, closes panels 22 and 5, and brings the switcher or
// the inventory back when asked to.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
struct Event_14015E570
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
    virtual void Send(Event_14015E570* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
    char padD8[0xD9 - 0xD8];
    bool bD9;                               // 0xD9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_14015E570* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_14015E570(Event_14015E570& tEvent, const char* szEvent, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_14015E570(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_14015E570(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_14015E570(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0
struct Unit
{
    char pad00[0xC];
    int mode;                               // 0x0C
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_000000014015F090();   // 0x000000014015F090
extern void* g_0000000141DEBE40;   // 0x0000000141DEBE40
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct IdObjectMap_1400DD120;
struct Unread_14014ED20;
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
// iblis: differs the map is handed over as the plain pointer that the global holds, and the second argument is unread
extern int g_0000000141DEBE38;   // 0x0000000141DEBE38
void sub_00000001400DCEF0(void* pMap, unsigned long long nKey, bool* pValue);   // 0x00000001400DCEF0
// iblis: differs the map is handed over as the plain pointer that the global holds
void sub_0000000140090BB0(int nPanel, bool bOpen);   // 0x0000000140090BB0
bool sub_000000014015B990();   // 0x000000014015B990
// iblis: differs this caller tests the returned bool
typedef unsigned int (*TickCount_14015E570)();
extern TickCount_14015E570 g_000000014154E420;   // 0x000000014154E420
extern unsigned int g_0000000141DEBE54;   // 0x0000000141DEBE54

// 0x000000014015E570
void sub_000000014015E570(int nBack)
{
    sub_000000014015F090();
    if (g_0000000141DEBE40)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nNone = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nNone);
        {
            Event_14015E570 tEvent;
            CLOSE_PANEL(tEvent, "NpcDialogPanel");
        }
        g_0000000141DEBE40 = nullptr;
    }
    if (g_0000000141DEBE38 == 7)
        return;
    if (IsFeatureEnabled(22))
    {
        sub_00000001400909B0(22, 0);
        bool bOpen = false;
        sub_00000001400DCEF0(g_0000000141E076B0, 0x92290ab1a63553b9ull, &bOpen);
        sub_000000014015F090();
        Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
        if (pUnit && pUnit->mode != 17 && nBack)
        {
            if (g_0000000141DCF25F)
            {
                Event_14015E570 tEvent;
                OPEN_PANEL(tEvent, "UISwitcher");
            }
            else
                sub_0000000140090BB0(1, false);
        }
        if (IsFeatureEnabled(5))
            sub_00000001400909B0(5, 0);
    }
    if (g_0000000141DEBE38 != 0 && sub_000000014015B990())
    {
        g_0000000141DEBE38 = 7;
        g_0000000141DEBE54 = g_000000014154E420();
    }
}
