// The waypoint panel opens: takes a hold on the input, picks the tab of the act the player stands in (or the last one before it that
// has a waypoint), opens the controller overlay and activates the visible children.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_14019C740
{
    Initializer_14019C740()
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
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_14019C740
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
    virtual void Send(Event_14019C740* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_14019C740* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x168 - 0x68];
    int nValue168;                          // 0x168
    char pad16C[0x1C8 - 0x16C];
    int aWaypoints[(0x434 - 0x1C8) / 4];    // 0x1C8
    int nValue434;                          // 0x434

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
#include "D2Assert.h"
struct D2LevelStrc
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char pad00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char pad00[0x18];
    D2RoomExStrc* data;                  // 0x18
};
struct D2UnitStrc
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
extern int g_0000000141E149A8;   // 0x0000000141E149A8
extern int g_0000000141D705E8;   // 0x0000000141D705E8
void* sub_0000000140180070();   // 0x0000000140180070
void sub_000000014019E2D0(Widget* pThis, int nValue);   // 0x000000014019E2D0
void sub_000000014019DE70(Widget* pThis);   // 0x000000014019DE70
void sub_000000014019E720(Widget* pThis, int nValue);   // 0x000000014019E720
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_000000014018A890(Widget* root, int value);   // 0x000000014018A890
void sub_000000014018A500(Widget* root);   // 0x000000014018A500
struct Panel_14018A2F0;
void sub_000000014018A2F0(Panel_14018A2F0* pThis, int nId);   // 0x000000014018A2F0
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
struct OptionalInt_14019B6F0
{
    int nValue;                             // 0x00
};
extern OptionalInt_14019B6F0 g_0000000141E149B8;   // 0x0000000141E149B8
extern bool g_0000000141E149BC;   // 0x0000000141E149BC

inline int GetAct_14019C740(D2UnitStrc* pPlayer)
{
    if (pPlayer)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (pRoom)
        {
            int nLevelId = pRoom->data->pLevel->nLevelId;
            if (nLevelId)
                return DATATBLS_GetActFromLevel(pPlayer->nItemsTxtVersion, nLevelId);
        }
    }
    return 0;
}
inline bool HasWaypoint_14019C740(int nWaypoint)
{
    unsigned char** ppBits = static_cast<unsigned char**>(sub_0000000140180070());
    D2_ASSERT(ppBits);
    int nBit = nWaypoint * 16;
    return (*ppBits)[nBit >> 3] & 1;
}

// 0x000000014019C740
void sub_000000014019C740(Widget* pPanel)
{
    static Initializer_14019C740 s_tInit;
    ++*(int*)g_0000000141F8A0E0;
    int nAct = GetAct_14019C740(sub_0000000140073B10(g_PlayerIndex));
    if (nAct >= g_0000000141E149A8)
        nAct = 0;
    for (long long i = nAct; i > 0; --i)
    {
        if (!HasWaypoint_14019C740(pPanel->aWaypoints[i]))
            nAct = nAct - 1;
    }
    g_0000000141D705E8 = nAct;
    sub_000000014019E2D0(pPanel, nAct);
    sub_000000014019DE70(pPanel);
    // 0x000000014019E720 never reads its first argument and no call sets it, so the original value is not known
    sub_000000014019E720(nullptr, pPanel->nValue168);
    if (g_0000000141EBE4B7)
    {
        auto nEvent = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
        auto nManager = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Event_14019C740 tEvent;
        tEvent.pData = nullptr;
        tEvent.bOwned = true;
        tEvent.nManager = nManager;
        tEvent.nEvent = nEvent;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ControllerOverlay", 18);
        tEvent.bOwned = true;
        Send(&tEvent);
        Widget* pOverlay = sub_000000014018B0C0();
        if (pOverlay)
        {
            sub_000000014018A890(pOverlay, pOverlay->nValue434);
            sub_000000014018A500(pOverlay);
            sub_000000014018A2F0(reinterpret_cast<Panel_14018A2F0*>(pOverlay), 19);
        }
        sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pPanel));
    }
    if (g_0000000141E149BC)
    {
        sub_000000014019E2D0(pPanel, g_0000000141E149B8.nValue);
        g_0000000141E149BC = false;
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnActivate();
}
