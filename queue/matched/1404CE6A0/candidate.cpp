#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_1404CE6A0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1404CE6A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1404CE6A0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_1404CE6A0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1404CE6A0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Target_1404CE6A0 { virtual void Destroy(unsigned int nFlags); };
extern void* g_0000000141736568[];   // 0x0000000141736568

// A small-buffer callable: bit 0 of its first word marks a heap object, otherwise the object sits inline.
struct Callback_1404C6B60
{
    unsigned long long nValue;              // 0x00
    char aInline[0x20];                     // 0x08

    Callback_1404C6B60() { nValue = (unsigned long long)g_0000000141736568; }
    Target_1404CE6A0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Target_1404CE6A0*)(nValue & ~1ull) : (Target_1404CE6A0*)this;
    }
    ~Callback_1404C6B60()
    {
        Target_1404CE6A0* pTarget = Get();
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
void sub_00000001404C6B60(Callback_1404C6B60* pCallback);   // 0x00000001404C6B60

extern int g_0000000141E16BB4;   // 0x0000000141E16BB4
extern int g_0000000141EFC158;   // 0x0000000141EFC158
extern bool g_0000000141ED497D;   // 0x0000000141ED497D
extern bool g_0000000141EDB11F;   // 0x0000000141EDB11F
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170510();   // 0x0000000140170510
int sub_0000000140823E40(void* pSetting);   // 0x0000000140823E40
// iblis: differs this caller tests the returned int
void sub_00000001404C6EE0();   // 0x00000001404C6EE0
void sub_00000001404D3890();   // 0x00000001404D3890
void sub_00000001404D4050();   // 0x00000001404D4050
void sub_00000001404D4180();   // 0x00000001404D4180

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();
    char unk0x08[0x48];
    bool active;                            // 0x50
    char unk0x51[7];
    Widget** begin;                         // 0x58
    unsigned long long count;               // 0x60
};

// Main menu start: opens the loading panel, applies the saved setting, starts the account query with its callback,
// updates the visible children, then runs the first-time or the regular menu set-up.
// 0x00000001404CE6A0
void sub_00000001404CE6A0(Widget* pMenu)
{
    g_0000000141E16BB4 = 1;
    {
        auto nAction = HashName("OpenPanel");
        auto nTarget = HashName("PanelManager");
        Event_1404CE6A0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "MainMenuLoadingPanel", sizeof("MainMenuLoadingPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    g_0000000141EFC158 = 1;
    if (sub_0000000140823E40(sub_0000000140170510()))
        g_0000000141ED497D = true;
    sub_00000001404C6EE0();
    {
        Callback_1404C6B60 tCallback;
        sub_00000001404C6B60(&tCallback);
    }
    Widget** ppEnd = pMenu->begin + pMenu->count;
    for (Widget** ppChild = pMenu->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Update();
    }
    if (g_0000000141EDB11F)
        sub_00000001404D3890();
    else
    {
        sub_00000001404D4050();
        sub_00000001404D4180();
    }
}
