#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140CCA320
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CCA320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CCA320* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CCA320* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CCA320*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

struct Widget;
Widget* sub_0000000140D0E050();   // 0x0000000140D0E050

struct Rule_140D17990
{
    char aData[0x108];
};

struct Rules_140D17990
{
    Rule_140D17990* pRules;                 // 0x00
    unsigned long long nCount;              // 0x08
};

struct Details_140D17990
{
    char pad0[8];
    Rules_140D17990* pRules;                // 0x08
};

struct DetailsPanel_140D17990
{
    char pad0[0x168];
    Details_140D17990* pDetails;            // 0x168
};
void sub_0000000140CF2080(DetailsPanel_140D17990* pPanel, Rule_140D17990* pRule, int nMode);   // 0x0000000140CF2080

struct Owner_140D17990
{
    char pad0[8];
    Rules_140D17990* pRules;                // 0x08

    void ShowRule(unsigned char nIndex);
};

// Opens the loot filter rule details panel on one rule.
// 0x0000000140D17990
void Owner_140D17990::ShowRule(unsigned char nIndex)
{
    Rules_140D17990* pList = pRules;
    if (!pList || nIndex >= pList->nCount)
        return;
    auto nAction = HashName("TogglePanel");
    auto nTarget = HashName("LootFilterOptionsPanelMessage");
    Event_140CCA320 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "LootFilterRuleDetailsPanel", sizeof("LootFilterRuleDetailsPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
    DetailsPanel_140D17990* pPanel = (DetailsPanel_140D17990*)sub_0000000140D0E050();
    if (pPanel)
    {
        sub_0000000140CF2080(pPanel, &pList->pRules[nIndex], 0);
        if (Details_140D17990* pDetails = pPanel->pDetails)
            pDetails->pRules = pRules;
    }
}
