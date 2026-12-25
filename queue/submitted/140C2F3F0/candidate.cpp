#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C2F3F0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C2F3F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C2F3F0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C2F3F0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C2F3F0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}


struct Child_140C2F3F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Close();                   // 0x38

    unsigned char aUnknown08[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_140C2F3F0
{
    Child_140C2F3F0** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_140C2F3F0** begin() const { return ppData; }
    Child_140C2F3F0** end() const { return ppData + nSize; }
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pHandler, int nState);   // 0x00000001406016E0
struct Panel
{
    char aUnknown00[0x440];
    Handler_1406016E0* widget;              // 0x440
};
Panel* sub_0000000140156960();   // 0x0000000140156960

struct Panel_140C2F3F0
{
    char aUnknown00[0x58];
    Children_140C2F3F0 tChildren;           // 0x58
};

// Closes the context menu, then every active child.
// 0x0000000140C2F3F0
void sub_0000000140C2F3F0(Panel_140C2F3F0* pPanel)
{
    if (g_0000000141DCF25F)
    {
        Panel* pPanels = sub_0000000140156960();
        if (pPanels && pPanels->widget)
        {
            Handler_1406016E0* pHandler = pPanels->widget;
            sub_00000001406016E0(pHandler, 1);
            sub_00000001406016E0(pHandler, 10);
        }
    }
    auto nAction = HashName("ClosePanel");
    auto nTarget = HashName("PanelManager");
    Event_140C2F3F0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ContextMenu", sizeof("ContextMenu"));
    tEvent.bFlag = true;
    Send(&tEvent);
    for (Child_140C2F3F0* pChild : pPanel->tChildren)
    {
        if (pChild->bActive)
            pChild->Close();
    }
}
