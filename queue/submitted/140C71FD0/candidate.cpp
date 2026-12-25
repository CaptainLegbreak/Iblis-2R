#include "D2R/Allocator.h"
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C71FD0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C71FD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C71FD0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
inline void Send(Event_140C71FD0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C71FD0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

const char* sub_0000000140C71C80(void* pThis, int nPanel);   // 0x0000000140C71C80

struct Panel_140C71FD0
{
    char unk0x000[0x3FC];
    int nPanel;                                 // 0x3FC, 2: none
};

// Asks the panel manager to close the panel this one has open, and forgets it.
// 0x0000000140C71FD0
void sub_0000000140C71FD0(Panel_140C71FD0* pThis)
{
    if (pThis->nPanel == 2)
    {
        pThis->nPanel = 2;
        return;
    }
    auto nEvent = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
    auto nManager = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Event_140C71FD0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    const char* szPanel = sub_0000000140C71C80(pThis, pThis->nPanel);
    if (szPanel)
    {
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, strlen(szPanel) + 1);
        tEvent.bFlag = true;
    }
    Send(&tEvent);
    pThis->nPanel = 2;
}
