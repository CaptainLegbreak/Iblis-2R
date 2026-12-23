#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140233DF0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140233DF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140233DF0* pMessage);
};

struct Owner_14065D120;
struct UI
{
    void* pVtbl;                                // 0x00
    char pad08[0xD0 - 0x08];
    Owner_14065D120* group;                    // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140233DF0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140233DF0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Map_1400A3BB0;
unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey);   // 0x00000001400A3BB0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

struct Widget
{
    char unk0x00[0x51];
    bool visible;                               // 0x51
    char unk0x52[0x438 - 0x52];
    int nPage;                                  // 0x438
};
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_000000014018A890(Widget* root, int value);   // 0x000000014018A890
void sub_000000014018A500(Widget* root);   // 0x000000014018A500
struct Panel_14018A2F0;
void sub_000000014018A2F0(Panel_14018A2F0* pThis, int nId);   // 0x000000014018A2F0
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120

__forceinline void SendPanel_140233DF0(const char* pAction, unsigned long long nSeed)
{
    auto nAction = sub_00000001400649B0(pAction, nSeed);
    auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Event_140233DF0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ControllerOverlay", sizeof("ControllerOverlay"));
    tEvent.bFlag = true;
    Send(&tEvent);
}

// Shows the controller overlay (in controller mode, when its setting is on, unless it is already up and not forced),
// resets it to its first pages and focuses the caller; with the setting off it unfocuses the caller and closes it.
// 0x0000000140233DF0
void sub_0000000140233DF0(Widget* pArg1, bool bForce)
{
    Object_140CC84C0* pObject = (Object_140CC84C0*)pArg1;
    if (!g_0000000141EBE4B7)
        return;
    if (sub_00000001400A3BB0((const Map_1400A3BB0*)g_0000000141EF6918, 0x58a6c9acc4942e9cull))
    {
        Widget* pOverlay = sub_000000014018B0C0();
        if (pOverlay && pOverlay->visible && !bForce)
            return;
        SendPanel_140233DF0("penPanel", 0xaf64024c86022d1eull);
        Widget* pPanel = sub_000000014018B0C0();
        if (pPanel)
        {
            sub_000000014018A890(pPanel, pPanel->nPage);
            sub_000000014018A500(pPanel);
            sub_000000014018A2F0((Panel_14018A2F0*)pPanel, 0x16);
            sub_000000014018A2F0((Panel_14018A2F0*)pPanel, 1);
        }
        sub_000000014066E600(pObject);
    }
    else
    {
        sub_000000014065D120(g_0000000141EF6910->group, (IObject_14065D120*)pObject);
        SendPanel_140233DF0("losePanel", 0xaf63fe4c86022652ull);
    }
}
