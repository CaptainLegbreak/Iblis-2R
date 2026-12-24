#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_1404822F0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1404822F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1404822F0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_1404822F0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1404822F0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1404822F0 { virtual void Destroy(unsigned int nFlags); };
extern void* g_0000000141649A90[];   // 0x0000000141649A90

// A small-buffer callable: bit 0 of its first word marks a heap object, otherwise the object sits inline.
struct Callback_14047ABE0
{
    unsigned long long nValue;              // 0x00
    char aInline[0x20];                     // 0x08

    Callback_14047ABE0() { nValue = (unsigned long long)g_0000000141649A90; }
    Target_1404822F0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Target_1404822F0*)(nValue & ~1ull) : (Target_1404822F0*)this;
    }
    ~Callback_14047ABE0()
    {
        Target_1404822F0* pTarget = Get();
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
void sub_000000014047ABE0(Callback_14047ABE0* pCallback);   // 0x000000014047ABE0

extern int g_0000000141D27934;   // 0x0000000141D27934
extern int g_0000000141E0CEE8;   // 0x0000000141E0CEE8
extern bool g_0000000141DE56A5;   // 0x0000000141DE56A5
extern bool g_0000000141DEBF77;   // 0x0000000141DEBF77
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140141D70();   // 0x0000000140141D70
int sub_00000001407B2D20(void* pSetting);   // 0x00000001407B2D20
// iblis: differs this caller tests the returned int
void sub_000000014047AF60();   // 0x000000014047AF60
void sub_0000000140487190();   // 0x0000000140487190
void sub_0000000140487930();   // 0x0000000140487930
void sub_0000000140487A60();   // 0x0000000140487A60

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
// 0x00000001404822F0
void sub_00000001404822F0(Widget* pMenu)
{
    g_0000000141D27934 = 1;
    {
        auto nAction = HashName("OpenPanel");
        auto nTarget = HashName("PanelManager");
        Event_1404822F0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "MainMenuLoadingPanel", sizeof("MainMenuLoadingPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    g_0000000141E0CEE8 = 1;
    if (sub_00000001407B2D20(sub_0000000140141D70()))
        g_0000000141DE56A5 = true;
    sub_000000014047AF60();
    {
        Callback_14047ABE0 tCallback;
        sub_000000014047ABE0(&tCallback);
    }
    Widget** ppEnd = pMenu->begin + pMenu->count;
    for (Widget** ppChild = pMenu->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Update();
    }
    if (g_0000000141DEBF77)
        sub_0000000140487190();
    else
    {
        sub_0000000140487930();
        sub_0000000140487A60();
    }
}
