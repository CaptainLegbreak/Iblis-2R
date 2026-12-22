#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140CE9D50
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
    ~Event_140CE9D50();
};

struct Manager_140CE9D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CE9D50* pMessage);
};

struct UI
{
    char pad0[0xB9];
    bool bEnabled;                              // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590


inline void Send(Event_140CE9D50* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CE9D50*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
}
inline Event_140CE9D50::~Event_140CE9D50()
{
    if (pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pData);
}

extern "C" __declspec(dllimport) int __stdcall GetKeyState(int nVirtKey);

struct SkillPointRequest_140CE9D50
{
    int nSkill;
    int nMode;
};

__forceinline void UseSkillPoint_140CE9D50(int nSkill, int nMode)
{
    auto nEvent = sub_00000001400649B0("seSkillPoint", 0xaf64084c86023750ull);
    auto nManager = sub_00000001400649B0("haracterStatsPanelMessage", 0xaf63fe4c86022652ull);
    SkillPointRequest_140CE9D50 tRequest;
    tRequest.nSkill = nSkill;
    tRequest.nMode = nMode;
    Event_140CE9D50 tEvent;
    tEvent.nManager = nManager;
    tEvent.pData = nullptr;
    tEvent.bFlag = false;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &tRequest, sizeof(tRequest));
    Send(&tEvent);
}

struct SkillButton_140CE9D50
{
    char pad000[0xA88];
    int nSkill;                                 // 0xA88
};
void sub_0000000140CEA100(SkillButton_140CE9D50* pButton);   // 0x0000000140CEA100

// Spends a skill point on the button's skill: shift-click (in controller mode) goes to the allocation helper,
// ctrl-click spends all points, alt-click one point and a plain click the default amount.
// 0x0000000140CE9D50
void sub_0000000140CE9D50(SkillButton_140CE9D50* pButton)
{
    if (GetKeyState(0x10) & 0x8000)
    {
        bool bEnabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
        if (bEnabled)
        {
            sub_0000000140CEA100(pButton);
            return;
        }
    }
    if (GetKeyState(0x11) & 0x8000)
        UseSkillPoint_140CE9D50(pButton->nSkill, 3);
    else
        UseSkillPoint_140CE9D50(pButton->nSkill, (GetKeyState(0x12) & 0x8000) ? 0 : 2);
}
