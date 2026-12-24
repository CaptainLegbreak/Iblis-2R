#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C4F370
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C4F370
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C4F370* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C4F370* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C4F370*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}


struct RuleEvent_140C4F370
{
    char _unk0x00[0x10];
    unsigned long long nRule;
};

extern void* g_0000000141E076B0;   // 0x0000000141E076B0
void sub_00000001400EDDC0(void* pStore, unsigned long long nKey, unsigned long long nValue);   // 0x00000001400EDDC0

// Store the selected loot filter rule and open the dialog.
// 0x0000000140C4F370
void sub_0000000140C4F370(void* pContext, const RuleEvent_140C4F370* pEvent)
{
    sub_00000001400EDDC0(g_0000000141E076B0, 0x51F42ADB06DE3BB9ull, pEvent->nRule);
    auto nAction = HashName("OpenPanel");
    auto nTarget = HashName("PanelManager");
    Event_140C4F370 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "LootFilterRenameRuleModal", sizeof("LootFilterRenameRuleModal"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
