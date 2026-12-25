#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_14013E4F0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_14013E4F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14013E4F0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_14013E4F0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_14013E4F0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(&g_0000000141998D18)->Free(pMessage->pData);
}


struct Widget;
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct IdObjectMap_1400DD120;
void sub_00000001400DCEF0(IdObjectMap_1400DD120& tMap, unsigned long long nId, const void* pValue);   // 0x00000001400DCEF0
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000

struct PanelView_14013E4F0
{
    char unk0x00[0x51];
    bool bOpen;                             // 0x51
};

inline void SetFlag_14013E4F0(void* pFlags, unsigned long long nKey, bool bValue)
{
    sub_00000001400DCEF0(*(IdObjectMap_1400DD120*)pFlags, nKey, &bValue);
}

// When the UI switcher is open, sets its two flags and closes it.
// 0x000000014013E4F0
void sub_000000014013E4F0()
{
    if (g_0000000141E076A8)
    {
        PanelView_14013E4F0* pPanel = reinterpret_cast<PanelView_14013E4F0*>(sub_0000000140620140(g_0000000141E076A8, "UISwitcher"));
        if (pPanel && pPanel->bOpen)
        {
            SetFlag_14013E4F0(g_0000000141E076B0, 0x56E7D51BC75D3895ull, true);
            SetFlag_14013E4F0(g_0000000141E076B0, 0xB7A0980A1670EAA1ull, g_0000000141DDF000[0x1E]);
        }
    }
    auto nAction = HashName("ClosePanel");
    auto nTarget = HashName("PanelManager");
    Event_14013E4F0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "UISwitcher", sizeof("UISwitcher"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
