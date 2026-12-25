// The waypoint panel opens: takes a hold on the input, picks the tab of the act the player stands in (or the last one before it that
// has a waypoint), opens the controller overlay and activates the visible children.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_140161410
{
    Initializer_140161410()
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
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140161410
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
    virtual void Send(Event_140161410* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140161410* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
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
extern int g_PlayerIndex;   // 0x0000000141DD2314
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
extern int g_0000000141D25728;   // 0x0000000141D25728
extern int g_0000000141C813E0;   // 0x0000000141C813E0
struct D2QuestRecordStrc;
extern D2QuestRecordStrc* g_0000000141DEBD08;   // 0x0000000141DEBD08
void sub_0000000140162DC0(Widget* pThis, int nValue);   // 0x0000000140162DC0
void sub_0000000140162960(Widget* pThis);   // 0x0000000140162960
void sub_0000000140163200(Widget* pThis, int nValue);   // 0x0000000140163200
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_0000000140156130(Widget* root, int value);   // 0x0000000140156130
void sub_0000000140155DA0(Widget* root);   // 0x0000000140155DA0
struct Panel_140155B90;
void sub_0000000140155B90(Panel_140155B90* pThis, int nId);   // 0x0000000140155B90
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
struct OptionalInt_140160410
{
    int nValue;                             // 0x00
};
extern OptionalInt_140160410 g_0000000141D25738;   // 0x0000000141D25738
extern bool g_0000000141D2573C;   // 0x0000000141D2573C

inline int GetAct_140161410(D2UnitStrc* pPlayer)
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
inline bool HasWaypoint_140161410(int nWaypoint)
{
    unsigned char** ppBits = reinterpret_cast<unsigned char**>(g_0000000141DEBD08);
    D2_ASSERT(ppBits);
    int nBit = nWaypoint * 16;
    return (*ppBits)[nBit >> 3] & 1;
}

// 0x0000000140161410
void sub_0000000140161410(Widget* pPanel)
{
    static Initializer_140161410 s_tInit;
    ++*(int*)g_0000000141E9ACD0;
    int nAct = GetAct_140161410(sub_000000014006B290(g_PlayerIndex));
    if (nAct >= g_0000000141D25728)
        nAct = 0;
    for (long long i = nAct; i > 0; --i)
    {
        if (!HasWaypoint_140161410(pPanel->aWaypoints[i]))
            nAct = nAct - 1;
    }
    g_0000000141C813E0 = nAct;
    sub_0000000140162DC0(pPanel, nAct);
    sub_0000000140162960(pPanel);
    // 0x0000000140163200 never reads its first argument and no call sets it, so the original value is not known
    sub_0000000140163200(nullptr, pPanel->nValue168);
    if (g_0000000141DCF25F)
    {
        auto nEvent = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
        auto nManager = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Event_140161410 tEvent;
        tEvent.pData = nullptr;
        tEvent.bOwned = true;
        tEvent.nManager = nManager;
        tEvent.nEvent = nEvent;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ControllerOverlay", 18);
        tEvent.bOwned = true;
        Send(&tEvent);
        Widget* pOverlay = sub_0000000140156960();
        if (pOverlay)
        {
            sub_0000000140156130(pOverlay, pOverlay->nValue434);
            sub_0000000140155DA0(pOverlay);
            sub_0000000140155B90(reinterpret_cast<Panel_140155B90*>(pOverlay), 19);
        }
        sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pPanel));
    }
    if (g_0000000141D2573C)
    {
        sub_0000000140162DC0(pPanel, g_0000000141D25738.nValue);
        g_0000000141D2573C = false;
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnActivate();
}
