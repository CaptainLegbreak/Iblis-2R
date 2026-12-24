#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Event_140C69240
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
    ~Event_140C69240();
};

struct Manager_140C69240
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C69240* pMessage);
};

struct UI
{
    char pad0[0xB9];
    bool bEnabled;                              // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328


inline void Send(Event_140C69240* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C69240*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
}
inline Event_140C69240::~Event_140C69240()
{
    if (pData)
        reinterpret_cast<IAllocator*>(g_0000000141998D18)->Free(pData);
}

extern "C" __declspec(dllimport) int __stdcall GetKeyState(int nVirtKey);

struct SkillPointRequest_140C69240
{
    int nSkill;
    int nMode;
};

__forceinline void UseSkillPoint_140C69240(int nSkill, int nMode)
{
    auto nEvent = sub_000000014005FAB0("seSkillPoint", 0xaf64084c86023750ull);
    auto nManager = sub_000000014005FAB0("haracterStatsPanelMessage", 0xaf63fe4c86022652ull);
    SkillPointRequest_140C69240 tRequest;
    tRequest.nSkill = nSkill;
    tRequest.nMode = nMode;
    Event_140C69240 tEvent;
    tEvent.nManager = nManager;
    tEvent.pData = nullptr;
    tEvent.bFlag = false;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), &tRequest, sizeof(tRequest));
    Send(&tEvent);
}

struct SkillButton_140C69240
{
    char pad000[0xA88];
    int nSkill;                                 // 0xA88
};
void sub_0000000140C695F0(SkillButton_140C69240* pButton);   // 0x0000000140C695F0

// Spends a skill point on the button's skill: shift-click (in controller mode) goes to the allocation helper,
// ctrl-click spends all points, alt-click one point and a plain click the default amount.
// 0x0000000140C69240
void sub_0000000140C69240(SkillButton_140C69240* pButton)
{
    if (GetKeyState(0x10) & 0x8000)
    {
        bool bEnabled = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
        if (bEnabled)
        {
            sub_0000000140C695F0(pButton);
            return;
        }
    }
    if (GetKeyState(0x11) & 0x8000)
        UseSkillPoint_140C69240(pButton->nSkill, 3);
    else
        UseSkillPoint_140C69240(pButton->nSkill, (GetKeyState(0x12) & 0x8000) ? 0 : 2);
}
