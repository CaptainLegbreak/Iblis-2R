#include "D2R/Allocator.h"
struct UI;
extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_00000001401619A0();   // 0x00000001401619A0
void sub_00000001415B0A60();   // 0x00000001415B0A60

// non-original: initializer token models the shared table's set-up on first use and its observed atexit thunk.
struct Init_1401637A0
{
    Init_1401637A0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Widget
{
    char unk0x00[0x51];
    bool visible;                            // 0x51
};
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDE58A;   // 0x0000000141EDE58A
extern bool g_0000000141EF690E;   // 0x0000000141EF690E
extern int g_000000014198C3C8;   // 0x000000014198C3C8
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_1401637A0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1401637A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401637A0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
inline void Send(Event_1401637A0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1401637A0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

int sub_0000000140162240(int nUnit);   // 0x0000000140162240
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A9CA0();   // 0x00000001400A9CA0
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs it returns whether the setting is on
void sub_0000000140163950(int nButton, bool bPressed);   // 0x0000000140163950

struct Button_1401637A0
{
    char unk0x00[0xC];
    int nUnit;                              // 0x0C
    int nButton;                            // 0x10
    bool bPressed;                          // 0x14
};

__forceinline void Unhandled_1401637A0()
{
    auto nEvent = sub_00000001400649B0("ontrollerInput", 0xaf63fe4c86022652ull);
    auto nManager = sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull);
    Event_1401637A0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "Unhandled", sizeof("Unhandled"));
    tEvent.bFlag = true;
    Send(&tEvent);
}

__forceinline bool IsBlocked_1401637A0()
{
    if (g_0000000141EDE58A)
        return true;
    if (g_0000000141EF6910)
    {
        Widget* pBlocking = sub_000000014068FC60(g_0000000141EF6910, "BlockingPanel");
        if (pBlocking && pBlocking->visible)
            return true;
    }
    return g_0000000141EF690E;
}

// A controller button event: reported back as unhandled outside the game while a blocking panel is up (or when input
// is off); otherwise the local player's button goes on, with the two shoulder buttons swapped when the setting says so.
// 0x00000001401637A0
bool sub_00000001401637A0(Button_1401637A0* pButton)
{
    if ((!g_0000000141EBE4B7 && IsBlocked_1401637A0()) || !g_000000014198C3C8)
    {
        Unhandled_1401637A0();
        return true;
    }
    int nUnit = sub_0000000140162240(pButton->nUnit);
    if (g_PlayerIndex == nUnit && nUnit != -1)
    {
        static Init_1401637A0 init;
        int nId = pButton->nButton;
        if (sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_00000001400A9CA0()))
        {
            if (nId == 0x40)
                nId = 0x80;
            else if (nId == 0x80)
                nId = 0x40;
        }
        sub_0000000140163950(nId, pButton->bPressed);
    }
    return true;
}
