#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C4F430
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C4F430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C4F430* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C4F430* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C4F430*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Widget;
Widget* sub_0000000140C8A790();   // 0x0000000140C8A790

struct Entry_140C714D0
{
    char aData[0x108];
};

struct Rules_140C94F50
{
    Entry_140C714D0* pRules;                 // 0x00
    unsigned long long nCount;              // 0x08
};

struct Details_140C94F50
{
    char pad0[8];
    Rules_140C94F50* pRules;                // 0x08
};

struct Panel_140C714D0
{
    void Select(Entry_140C714D0* pEntry, int nIndex);   // 0x0000000140C714D0
    char pad0[0x168];
    Details_140C94F50* pDetails;            // 0x168
};

struct Owner_140C94F50
{
    char pad0[8];
    Rules_140C94F50* pRules;                // 0x08

    void ShowRule(unsigned char nIndex);
};

// Opens the loot filter rule details panel on one rule.
// 0x0000000140C94F50
void Owner_140C94F50::ShowRule(unsigned char nIndex)
{
    Rules_140C94F50* pList = pRules;
    if (!pList || nIndex >= pList->nCount)
        return;
    auto nAction = HashName("TogglePanel");
    auto nTarget = HashName("LootFilterOptionsPanelMessage");
    Event_140C4F430 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "LootFilterRuleDetailsPanel", sizeof("LootFilterRuleDetailsPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
    Panel_140C714D0* pPanel = (Panel_140C714D0*)sub_0000000140C8A790();
    if (pPanel)
    {
        pPanel->Select(&pList->pRules[nIndex], 0);
        if (Details_140C94F50* pDetails = pPanel->pDetails)
            pDetails->pRules = pRules;
    }
}
