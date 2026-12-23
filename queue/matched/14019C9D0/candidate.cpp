#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_14019C9D0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_14019C9D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14019C9D0* pMessage);
};

struct Owner_14065D120;
struct UI
{
    unsigned char reserved[0xD0];
    Owner_14065D120* group;   // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_14019C9D0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_14019C9D0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_000000014019C9D0
{
    Initializer_000000014019C9D0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_000000014198C06E;   // 0x000000014198C06E
extern bool g_0000000141E149BC;   // 0x0000000141E149BC

struct Child_14019C9D0
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Vf4(); virtual void Vf5(); virtual void Vf6();
    virtual void Vf7();   // 0x38
    char pad08[0x48];
    bool b50;               // 0x50
};
struct Screen_14019C9D0
{
    char pad00[0x58];
    Child_14019C9D0** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
};

// Screen opening: drops one reference on the shared slots, notes once that the player is in a room, hands the
// screen to the UI owner and closes the controller overlay when in game, then calls slot 7 of each enabled child.
// 0x000000014019C9D0
void sub_000000014019C9D0(Screen_14019C9D0* pScreen)
{
    static Initializer_000000014019C9D0 s_tInit;
    --*(int*)g_0000000141F8A0E0;
    g_0000000141E149BC = false;
    if (!g_000000014198C06E && sub_0000000140073B10(g_PlayerIndex))
    {
        if (UNITS_GetRoom((D2UnitStrc*)sub_0000000140073B10(g_PlayerIndex)))
            g_000000014198C06E = true;
    }
    if (g_0000000141EBE4B7)
    {
        sub_000000014065D120(g_0000000141EF6910->group, (IObject_14065D120*)pScreen);
        auto nAction = HashName("ClosePanel");
        auto nTarget = HashName("PanelManager");
        Event_14019C9D0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ControllerOverlay", sizeof("ControllerOverlay"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    Child_14019C9D0** pBegin = pScreen->pChildren;
    Child_14019C9D0** pEnd = pBegin + pScreen->nChildren;
    for (Child_14019C9D0** p = pBegin; p != pEnd; ++p)
    {
        if ((*p)->b50)
            (*p)->Vf7();
    }
}
