#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CA97F0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CA97F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CA97F0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CA97F0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CA97F0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Widget;
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60

struct PanelView_140CA97F0
{
    char unk0x00[0x50];
    bool bOpen;                             // 0x50
};
struct Screen_140CA97F0
{
    char unk0x000[0x1AC];
    bool bRewardsOpen;                      // 0x1AC
};

// Remembers whether the chronicle rewards panel was open, then closes it.
// 0x0000000140CA97F0
void sub_0000000140CA97F0(Screen_140CA97F0* pScreen)
{
    PanelView_140CA97F0* pPanel;
    pScreen->bRewardsOpen = g_0000000141EF6910
        && (pPanel = reinterpret_cast<PanelView_140CA97F0*>(sub_000000014068FC60(g_0000000141EF6910, "ChronicleRewardsPanel")))
        && pPanel->bOpen;
    auto nAction = HashName("ClosePanel");
    auto nTarget = HashName("PanelManager");
    Event_140CA97F0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ChronicleRewardsPanel", sizeof("ChronicleRewardsPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
