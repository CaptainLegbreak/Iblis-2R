#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140CE9F40
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CE9F40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CE9F40* pMessage);
};

struct StatButton_140CE9F40;
struct Focus_140CE9F40
{
    char pad000[0x190];
    StatButton_140CE9F40* pFocused;         // 0x190
};
struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
    bool bEnabled;                          // 0xB9
    char padBA[0xD0 - 0xBA];
    Focus_140CE9F40* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CE9F40* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CE9F40*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

struct InputData_140CE9F40
{
    char pad00[0x10];
    int nButton;                            // 0x10
    char pad14[5];
    bool bRepeat;                           // 0x19
};
struct Message_140CE9F40
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    InputData_140CE9F40* pData;             // 0x10
};
struct StatButton_140CE9F40
{
    char pad000[0x57A];
    bool inactive;                          // 0x57A
    char pad57B[2];
    bool bHeld;                             // 0x57D
    char pad57E[0xA88 - 0x57E];
    int nStat;                              // 0xA88
};
struct SpendPoint_140CE9F40
{
    int nStat;
    int nAmount;
};
void sub_0000000140CEA100(StatButton_140CE9F40* pButton);   // 0x0000000140CEA100
void* sub_0000000140673A30(void* pThis, unsigned long long* pTypeId);   // 0x0000000140673A30
void* sub_000000014066D900(void* pThis, unsigned long long* pTypeId);   // 0x000000014066D900

__forceinline void SpendPoint_140CE9F40_Send(StatButton_140CE9F40* pButton, int nAmount)
{
    SpendPoint_140CE9F40 tSpend;
    tSpend.nAmount = nAmount;
    tSpend.nStat = pButton->nStat;
    auto nAction = sub_00000001400649B0("seSkillPoint", 0xaf64084c86023750ull);
    auto nTarget = sub_00000001400649B0("haracterStatsPanelMessage", 0xaf63fe4c86022652ull);
    Event_140CE9F40 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = false;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &tSpend, sizeof(tSpend));
    Send(&tEvent);
}

// A stat button's controller input while it has focus: button 4 shows its details (controller mode), buttons 1 and
// 0 spend a point on the stat (3 or 2 as the amount code); the rest goes to the base handlers.
// 0x0000000140CE9F40
void sub_0000000140CE9F40(StatButton_140CE9F40* pButton, Message_140CE9F40* pMessage)
{
    if (!pButton->inactive)
    {
        UI* pUI = g_0000000141EF6910;
        if (!(pUI && pUI->pending) && pUI->group->pFocused == pButton
            && pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
            && pMessage->nEvent == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
        {
            InputData_140CE9F40* pData = pMessage->pData;
            if (!pButton->bHeld || pData->bRepeat)
            {
                int nButton = pData->nButton;
                if (nButton == 4)
                {
                    if (!pUI->bEnabled)
                        goto Base;
                    sub_0000000140CEA100(pButton);
                    return;
                }
                if (nButton == 1)
                    SpendPoint_140CE9F40_Send(pButton, 3);
                else if (nButton == 0)
                    SpendPoint_140CE9F40_Send(pButton, 2);
                else
                    goto Base;
                return;
            }
        }
    }
Base:
    if (pMessage->nTarget != 0x4ae067c6248b6042ull)
        sub_0000000140673A30(pButton, &pMessage->nTarget);
    else
        sub_000000014066D900(pButton, &pMessage->nTarget);
}
