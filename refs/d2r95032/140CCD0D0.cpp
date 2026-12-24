#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CCD0D0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CCD0D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CCD0D0* pMessage);
};

struct UI
{
    char pad0[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CCD0D0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CCD0D0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern bool g_0000000141F58E4D;   // 0x0000000141F58E4D
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Refresh();
    char unk0x08[0x48];
    bool active;                            // 0x50
    char unk0x51[7];
    Widget** begin;                         // 0x58
    unsigned long long count;               // 0x60
};
Widget* sub_0000000140CD0450();   // 0x0000000140CD0450
void sub_0000000140CF82D0(Widget* pWidget);   // 0x0000000140CF82D0
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60

// Leaving the button binding screen: when controller input is on, resets the binding list; outside the game,
// resets both tabs of the options panel and closes the button binding modal if it is open; then refreshes every
// visible child.
// 0x0000000140CCD0D0
void sub_0000000140CCD0D0(Widget* pPanel)
{
    bool bEnabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (bEnabled)
    {
        Widget* pList = sub_0000000140CD0450();
        if (pList)
        {
            sub_0000000140CF82D0(pList);
            g_0000000141F58E4D = false;
        }
    }
    if (g_0000000141EBE4B7)
    {
        Widget* pOptions = sub_000000014018B0C0();
        if (pOptions)
        {
            Widget* pTabs = *(Widget**)((char*)pOptions + 0x440);
            if (pTabs)
            {
                sub_0000000140670F90((Handler_140670F90*)pTabs, 0);
                sub_0000000140670F90((Handler_140670F90*)pTabs, 1);
            }
        }
        if (g_0000000141EF6910 && sub_000000014068FC60(g_0000000141EF6910, "ButtonBindingModal"))
        {
            auto nAction = HashName("ClosePanel");
            auto nTarget = HashName("PanelManager");
            Event_140CCD0D0 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ButtonBindingModal", sizeof("ButtonBindingModal"));
            tEvent.bFlag = true;
            Send(&tEvent);
        }
    }
    Widget** ppEnd = pPanel->begin + pPanel->count;
    for (Widget** ppChild = pPanel->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Refresh();
    }
}
