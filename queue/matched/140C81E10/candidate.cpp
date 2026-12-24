#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C81E10
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C81E10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C81E10* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_140C81E10* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C81E10*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_0000000140C807B0();   // 0x0000000140C807B0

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
    virtual EnumType_0000000140122310* GetType();
};
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140

struct AdvancedStatsPanel_140C81E10 : Widget
{
    char unk0x08[0x168 - 0x08];
    void* pUnit;                                // 0x168
    void sub_0000000140C814B0();                // 0x0000000140C814B0
};

__forceinline bool IsA_140C81E10(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Toggles the advanced stats panel; when it is open, shows the given unit in it, or closes it again when there is none.
// 0x0000000140C81E10
void sub_0000000140C81E10(void* pUnit)
{
    Event_140C81E10 tClose;
    {
        auto nAction = sub_000000014005FAB0("ogglePanel", 0xaf64094c86023903ull);
        auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Event_140C81E10 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "AdvancedStatsPanel", sizeof("AdvancedStatsPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    if (!g_0000000141E076A8)
        return;
    Widget* pWidget = sub_0000000140620140(g_0000000141E076A8, "AdvancedStatsPanel");
    if (!pWidget || !IsA_140C81E10(pWidget, sub_0000000140C807B0()))
        return;
    AdvancedStatsPanel_140C81E10* pPanel = (AdvancedStatsPanel_140C81E10*)pWidget;
    if (pUnit)
    {
        pPanel->pUnit = pUnit;
        pPanel->sub_0000000140C814B0();
    }
    else
    {
        auto nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
        auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Event_140C81E10& tEvent = tClose;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "AdvancedStatsPanel", sizeof("AdvancedStatsPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
}
