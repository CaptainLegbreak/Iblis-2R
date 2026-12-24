#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_1401EF7C0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1401EF7C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401EF7C0* pMessage);
};

struct Owner_1405FED20;
struct UI
{
    void* pVtbl;                                // 0x00
    char pad08[0xD0 - 0x08];
    Owner_1405FED20* group;                    // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_1401EF7C0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1401EF7C0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Map_1400932B0;
unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey);   // 0x00000001400932B0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

struct Widget
{
    char unk0x00[0x51];
    bool visible;                               // 0x51
    char unk0x52[0x438 - 0x52];
    int nPage;                                  // 0x438
};
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_0000000140156130(Widget* root, int value);   // 0x0000000140156130
void sub_0000000140155DA0(Widget* root);   // 0x0000000140155DA0
struct Panel_140155B90;
void sub_0000000140155B90(Panel_140155B90* pThis, int nId);   // 0x0000000140155B90
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20

__forceinline void SendPanel_1401EF7C0(const char* pAction, unsigned long long nSeed)
{
    auto nAction = sub_000000014005FAB0(pAction, nSeed);
    auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Event_1401EF7C0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ControllerOverlay", sizeof("ControllerOverlay"));
    tEvent.bFlag = true;
    Send(&tEvent);
}

// Shows the controller overlay (in controller mode, when its setting is on, unless it is already up and not forced),
// resets it to its first pages and focuses the caller; with the setting off it unfocuses the caller and closes it.
// 0x00000001401EF7C0
void sub_00000001401EF7C0(Widget* pArg1, bool bForce)
{
    Object_140C4D2B0* pObject = (Object_140C4D2B0*)pArg1;
    if (!g_0000000141DCF25F)
        return;
    if (sub_00000001400932B0((const Map_1400932B0*)g_0000000141E076B0, 0x58a6c9acc4942e9cull))
    {
        Widget* pOverlay = sub_0000000140156960();
        if (pOverlay && pOverlay->visible && !bForce)
            return;
        SendPanel_1401EF7C0("penPanel", 0xaf64024c86022d1eull);
        Widget* pPanel = sub_0000000140156960();
        if (pPanel)
        {
            sub_0000000140156130(pPanel, pPanel->nPage);
            sub_0000000140155DA0(pPanel);
            sub_0000000140155B90((Panel_140155B90*)pPanel, 0x16);
            sub_0000000140155B90((Panel_140155B90*)pPanel, 1);
        }
        sub_00000001405FECC0(pObject);
    }
    else
    {
        sub_00000001405FED20(g_0000000141E076A8->group, (IObject_1405FED20*)pObject);
        SendPanel_1401EF7C0("losePanel", 0xaf63fe4c86022652ull);
    }
}
