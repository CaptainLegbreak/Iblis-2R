#include "D2R/Allocator.h"
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

__declspec(noalias) unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
// noalias: the link had this function's body and knew that it changes nothing the caller reads
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140CAB200
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CAB200
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CAB200* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140CAB200* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CAB200*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Unload();
    char unk0x08[0x48];
    bool active;                                // 0x50
    char unk0x51[7];
    Widget** begin;                             // 0x58
    unsigned long long count;                   // 0x60
};
struct Overlay_140CAB200
{
    char unk0x000[0x440];
    Widget* pButtons;                           // 0x440
};
Overlay_140CAB200* sub_000000014018B0C0();   // 0x000000014018B0C0
// iblis: differs the overlay's button bar is read here
void sub_0000000140670F90(Widget* pWidget, int nIndex);   // 0x0000000140670F90
struct Result_14008D2C0
{
    void Reset();                               // 0x000000014008D2C0
};

struct Panel_140CAB200 : Widget
{
    char unk0x68[0x2B0 - 0x68];
    Result_14008D2C0 tResult;                   // 0x2B0
};

// Unloads the panel: resets two controller hint buttons, closes the context menu, unloads every active child, asks the
// panel manager to unload this panel by name and clears the panel's pending result.
// 0x0000000140CAB200
void sub_0000000140CAB200(Panel_140CAB200* pPanel)
{
    if (g_0000000141EBE4B7)
    {
        Overlay_140CAB200* pOverlay = sub_000000014018B0C0();
        if (pOverlay && pOverlay->pButtons)
        {
            Widget* pButtons = pOverlay->pButtons;
            sub_0000000140670F90(pButtons, 1);
            sub_0000000140670F90(pButtons, 10);
        }
    }
    {
        auto nAction = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Event_140CAB200 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ContextMenu", sizeof("ContextMenu"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    Widget** ppEnd = pPanel->begin + pPanel->count;
    for (Widget** ppChild = pPanel->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Unload();
    }
    auto nAction = sub_00000001400649B0("nloadPanel", 0xaf64084c86023750ull);
    auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    const char* szName = *(const char**)((char*)pPanel + 8);
    Event_140CAB200 tUnload;
    tUnload.pData = nullptr;
    tUnload.bFlag = true;
    tUnload.nManager = nTarget;
    tUnload.nEvent = nAction;
    if (szName)
    {
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tUnload), szName, strlen(szName) + 1);
        tUnload.bFlag = true;
    }
    Send(&tUnload);
    pPanel->tResult.Reset();
}
