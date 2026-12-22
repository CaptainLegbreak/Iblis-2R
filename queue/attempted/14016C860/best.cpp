#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_14016C860
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_14016C860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14016C860* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_14016C860* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_14016C860*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}


struct Widget;
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
void sub_00000001400F8DE0(void*, unsigned long long, bool*);   // 0x00000001400F8DE0
bool sub_00000001400A03E0(int nValue);   // 0x00000001400A03E0

struct PanelView_14016C860
{
    char unk0x00[0x51];
    bool bOpen;                             // 0x51
};

inline void SetFlag_14016C860(void* pFlags, unsigned long long nKey, bool bValue)
{
    sub_00000001400F8DE0(pFlags, nKey, &bValue);
}

// When the UI switcher is open, sets its two flags and closes it.
// 0x000000014016C860
void sub_000000014016C860()
{
    if (g_0000000141EF6910)
    {
        PanelView_14016C860* pPanel = reinterpret_cast<PanelView_14016C860*>(sub_000000014068FC60(g_0000000141EF6910, "UISwitcher"));
        if (pPanel && pPanel->bOpen)
        {
            SetFlag_14016C860(g_0000000141EF6918, 0x56E7D51BC75D3895ull, true);
            SetFlag_14016C860(g_0000000141EF6918, 0xB7A0980A1670EAA1ull, sub_00000001400A03E0(0x1E));
        }
    }
    auto nAction = HashName("ClosePanel");
    auto nTarget = HashName("PanelManager");
    Event_14016C860 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "UISwitcher", sizeof("UISwitcher"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
