#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140D041A0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D041A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D041A0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140D041A0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D041A0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_0000000140D02B40();   // 0x0000000140D02B40

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();
};
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60

struct AdvancedStatsPanel_140D041A0 : Widget
{
    char unk0x08[0x168 - 0x08];
    void* pUnit;                                // 0x168
    void sub_0000000140D03840();                // 0x0000000140D03840
};

__forceinline bool IsA_140D041A0(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Toggles the advanced stats panel; when it is open, shows the given unit in it, or closes it again when there is none.
// 0x0000000140D041A0
void sub_0000000140D041A0(void* pUnit)
{
    Event_140D041A0 tClose;
    {
        auto nAction = sub_00000001400649B0("ogglePanel", 0xaf64094c86023903ull);
        auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Event_140D041A0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "AdvancedStatsPanel", sizeof("AdvancedStatsPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    if (!g_0000000141EF6910)
        return;
    Widget* pWidget = sub_000000014068FC60(g_0000000141EF6910, "AdvancedStatsPanel");
    if (!pWidget || !IsA_140D041A0(pWidget, sub_0000000140D02B40()))
        return;
    AdvancedStatsPanel_140D041A0* pPanel = (AdvancedStatsPanel_140D041A0*)pWidget;
    if (pUnit)
    {
        pPanel->pUnit = pUnit;
        pPanel->sub_0000000140D03840();
    }
    else
    {
        auto nAction = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Event_140D041A0& tEvent = tClose;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "AdvancedStatsPanel", sizeof("AdvancedStatsPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
}
