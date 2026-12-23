// Leaves the talk with a character: frees the talk's data and its dialog, closes panels 22 and 5, and brings the switcher or
// the inventory back when asked to.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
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
struct Event_140195360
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
    virtual void Send(Event_140195360* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
    char padD8[0xD9 - 0xD8];
    bool bD9;                               // 0xD9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_140195360* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140195360(Event_140195360& tEvent, const char* szEvent, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140195360(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140195360(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140195360(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
void sub_00000001400A1070(int nPanel, int nMode);   // 0x00000001400A1070
struct Unit
{
    char pad00[0xC];
    int mode;                               // 0x0C
};
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140197540();   // 0x0000000140197540
extern void* g_0000000141EDB0A8;   // 0x0000000141EDB0A8
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
struct IdObjectMap_1400F9010;
struct Unread_140183680;
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
// iblis: differs the map is handed over as the plain pointer that the global holds, and the second argument is unread
extern int g_0000000141EDB0A0;   // 0x0000000141EDB0A0
void sub_00000001400F8DE0(void* pMap, unsigned long long nKey, bool* pValue);   // 0x00000001400F8DE0
// iblis: differs the map is handed over as the plain pointer that the global holds
void sub_00000001400A12D0(int nPanel, bool bOpen);   // 0x00000001400A12D0
bool sub_00000001401926F0();   // 0x00000001401926F0
typedef unsigned int (*TickCount_140195360)();
extern TickCount_140195360 g_00000001415DC420;   // 0x00000001415DC420
extern unsigned int g_0000000141EDB0BC;   // 0x0000000141EDB0BC

// 0x0000000140195360
void sub_0000000140195360(int nBack)
{
    sub_0000000140197540();
    if (g_0000000141EDB0A8)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nNone = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nNone);
        {
            Event_140195360 tEvent;
            CLOSE_PANEL(tEvent, "NpcDialogPanel");
        }
        g_0000000141EDB0A8 = nullptr;
    }
    if (g_0000000141EDB0A0 == 7)
        return;
    if (sub_00000001400A03E0(22))
    {
        sub_00000001400A1070(22, 0);
        bool bOpen = false;
        sub_00000001400F8DE0(g_0000000141EF6918, 0x92290ab1a63553b9ull, &bOpen);
        sub_0000000140197540();
        Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
        if (pUnit && pUnit->mode != 17 && nBack)
        {
            if (g_0000000141EBE4B7)
            {
                Event_140195360 tEvent;
                OPEN_PANEL(tEvent, "UISwitcher");
            }
            else
                sub_00000001400A12D0(1, false);
        }
        if (sub_00000001400A03E0(5))
            sub_00000001400A1070(5, 0);
    }
    if (g_0000000141EDB0A0 != 0 && sub_00000001401926F0())
    {
        g_0000000141EDB0A0 = 7;
        g_0000000141EDB0BC = g_00000001415DC420();
    }
}
