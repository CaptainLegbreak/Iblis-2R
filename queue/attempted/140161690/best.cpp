#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140161690
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140161690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140161690* pMessage);
};

struct Owner_1405FED20;
struct UI
{
    unsigned char reserved[0xD0];
    Owner_1405FED20* group;   // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140161690* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140161690*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_0000000140161690
{
    Initializer_0000000140161690()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20
struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_000000014189D08E;   // 0x000000014189D08E
extern bool g_0000000141D2573C;   // 0x0000000141D2573C

struct Child_140161690
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Vf4(); virtual void Vf5(); virtual void Vf6();
    virtual void Vf7();   // 0x38
    char pad08[0x48];
    bool b50;               // 0x50
};
struct Screen_140161690
{
    char pad00[0x58];
    Child_140161690** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
};

// Screen opening: drops one reference on the shared slots, notes once that the player is in a room, hands the
// screen to the UI owner and closes the controller overlay when in game, then calls slot 7 of each enabled child.
// 0x0000000140161690
void sub_0000000140161690(Screen_140161690* pScreen)
{
    static Initializer_0000000140161690 s_tInit;
    --*(int*)g_0000000141E9ACD0;
    g_0000000141D2573C = false;
    if (!g_000000014189D08E && sub_000000014006B290(g_PlayerIndex))
    {
        if (UNITS_GetRoom((D2UnitStrc*)sub_000000014006B290(g_PlayerIndex)))
            g_000000014189D08E = true;
    }
    if (g_0000000141DCF25F)
    {
        sub_00000001405FED20(g_0000000141E076A8->group, (IObject_1405FED20*)pScreen);
        auto nAction = HashName("ClosePanel");
        auto nTarget = HashName("PanelManager");
        Event_140161690 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ControllerOverlay", sizeof("ControllerOverlay"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    Child_140161690** pBegin = pScreen->pChildren;
    Child_140161690** pEnd = pBegin + pScreen->nChildren;
    for (Child_140161690** p = pBegin; p != pEnd; ++p)
    {
        if ((*p)->b50)
            (*p)->Vf7();
    }
}
