#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C2DC80
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C2DC80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C2DC80* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C2DC80* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C2DC80*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Widget;
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140

struct PanelView_140C2DC80
{
    char unk0x00[0x50];
    bool bOpen;                             // 0x50
};
struct Screen_140C2DC80
{
    char unk0x000[0x1A4];
    bool bRewardsOpen;                      // 0x1AC
};

// Remembers whether the chronicle rewards panel was open, then closes it.
// 0x0000000140C2DC80
void sub_0000000140C2DC80(Screen_140C2DC80* pScreen)
{
    PanelView_140C2DC80* pPanel;
    pScreen->bRewardsOpen = g_0000000141E076A8
        && (pPanel = reinterpret_cast<PanelView_140C2DC80*>(sub_0000000140620140(g_0000000141E076A8, "ChronicleRewardsPanel")))
        && pPanel->bOpen;
    auto nAction = HashName("ClosePanel");
    auto nTarget = HashName("PanelManager");
    Event_140C2DC80 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ChronicleRewardsPanel", sizeof("ChronicleRewardsPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
