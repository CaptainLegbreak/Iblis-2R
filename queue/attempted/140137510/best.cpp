#include "D2R/Allocator.h"
struct UI;
extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_0000000140135760();   // 0x0000000140135760
void sub_00000001415222E0();   // 0x00000001415222E0

// non-original: initializer token models the shared table's set-up on first use and its observed atexit thunk.
struct Init_140137510
{
    Init_140137510()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Widget
{
    char unk0x00[0x51];
    bool visible;                            // 0x51
};
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DEF18F;   // 0x0000000141DEF18F
extern bool g_0000000141E076A6;   // 0x0000000141E076A6
extern int g_000000014189D3E8;   // 0x000000014189D3E8
extern int g_PlayerIndex;   // 0x0000000141DD2314

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140137510
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140137510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140137510* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
inline void Send(Event_140137510* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140137510*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

int sub_0000000140136000(int nUnit);   // 0x0000000140136000
struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400990D0();   // 0x00000001400990D0
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs it returns whether the setting is on
void sub_0000000140137630(int nButton, bool bPressed);   // 0x0000000140137630

struct Button_140137510
{
    char unk0x00[0xC];
    int nUnit;                              // 0x0C
    int nButton;                            // 0x10
    bool bPressed;                          // 0x14
};

__forceinline void Unhandled_140137510()
{
    auto nEvent = sub_000000014005FAB0("ontrollerInput", 0xaf63fe4c86022652ull);
    auto nManager = sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull);
    Event_140137510 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "Unhandled", sizeof("Unhandled"));
    tEvent.bFlag = true;
    Send(&tEvent);
}

__forceinline bool IsBlocked_140137510()
{
    if (g_0000000141DEF18F)
        return true;
    if (g_0000000141E076A8)
    {
        Widget* pBlocking = sub_0000000140620140(g_0000000141E076A8, "BlockingPanel");
        if (pBlocking && pBlocking->visible)
            return true;
    }
    return g_0000000141E076A6;
}

// A controller button event: reported back as unhandled outside the game while a blocking panel is up (or when input
// is off); otherwise the local player's button goes on, with the two shoulder buttons swapped when the setting says so.
// 0x0000000140137510
bool sub_0000000140137510(Button_140137510* pButton)
{
    if ((!g_0000000141DCF25F && IsBlocked_140137510()) || !g_000000014189D3E8)
    {
        Unhandled_140137510();
        return true;
    }
    int nUnit = sub_0000000140136000(pButton->nUnit);
    if (g_PlayerIndex == nUnit && nUnit != -1)
    {
        static Init_140137510 init;
        int nId = pButton->nButton;
        if (sub_00000001407B2D20((sub_00000001407B2D20_Pipe*)sub_00000001400990D0()))
        {
            if (nId == 0x40)
                nId = 0x80;
            else if (nId == 0x80)
                nId = 0x40;
        }
        sub_0000000140137630(nId, pButton->bPressed);
    }
    return true;
}
