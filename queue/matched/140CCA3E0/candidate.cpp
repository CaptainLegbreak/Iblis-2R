#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CCA3E0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CCA3E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CCA3E0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CCA3E0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CCA3E0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}


struct RuleEvent_140CCA3E0
{
    char _unk0x00[0x10];
    unsigned long long nRule;
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918
void sub_000000014010D180(void* pStore, unsigned long long nKey, unsigned long long nValue);   // 0x000000014010D180

// Store the selected loot filter rule and open the dialog.
// 0x0000000140CCA3E0
void sub_0000000140CCA3E0(void* pContext, const RuleEvent_140CCA3E0* pEvent)
{
    sub_000000014010D180(g_0000000141EF6918, 0x51F42ADB06DE3BB9ull, pEvent->nRule);
    auto nAction = HashName("OpenPanel");
    auto nTarget = HashName("PanelManager");
    Event_140CCA3E0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "LootFilterDeleteRuleModal", sizeof("LootFilterDeleteRuleModal"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
