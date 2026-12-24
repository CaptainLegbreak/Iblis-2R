#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Event_140C69430
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C69430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C69430* pMessage);
};

struct StatButton_140C69430;
struct Focus_140C69430
{
    char pad000[0x190];
    StatButton_140C69430* pFocused;         // 0x190
};
struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
    bool bEnabled;                          // 0xB9
    char padBA[0xD0 - 0xBA];
    Focus_140C69430* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C69430* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C69430*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141998D18)->Free(pMessage->pData);
}

struct InputData_140C69430
{
    char pad00[0x10];
    int nButton;                            // 0x10
    char pad14[5];
    bool bRepeat;                           // 0x19
};
struct Message_140C69430
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    InputData_140C69430* pData;             // 0x10
};
struct StatButton_140C69430
{
    char pad000[0x57A];
    bool inactive;                          // 0x57A
    char pad57B[2];
    bool bHeld;                             // 0x57D
    char pad57E[0xA88 - 0x57E];
    int nStat;                              // 0xA88
};
struct SpendPoint_140C69430
{
    int nStat;
    int nAmount;
};
void sub_0000000140C695F0(StatButton_140C69430* pButton);   // 0x0000000140C695F0
void* sub_0000000140604180(void* pThis, unsigned long long* pTypeId);   // 0x0000000140604180
void* sub_00000001405FDFC0(void* pThis, unsigned long long* pTypeId);   // 0x00000001405FDFC0

__forceinline void SpendPoint_140C69430_Send(StatButton_140C69430* pButton, int nAmount)
{
    SpendPoint_140C69430 tSpend;
    tSpend.nAmount = nAmount;
    tSpend.nStat = pButton->nStat;
    auto nAction = sub_000000014005FAB0("seSkillPoint", 0xaf64084c86023750ull);
    auto nTarget = sub_000000014005FAB0("haracterStatsPanelMessage", 0xaf63fe4c86022652ull);
    Event_140C69430 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = false;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), &tSpend, sizeof(tSpend));
    Send(&tEvent);
}

// A stat button's controller input while it has focus: button 4 shows its details (controller mode), buttons 1 and
// 0 spend a point on the stat (3 or 2 as the amount code); the rest goes to the base handlers.
// 0x0000000140C69430
void sub_0000000140C69430(StatButton_140C69430* pButton, Message_140C69430* pMessage)
{
    if (!pButton->inactive)
    {
        UI* pUI = g_0000000141E076A8;
        if (!(pUI && pUI->pending) && pUI->group->pFocused == pButton
            && pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
            && pMessage->nEvent == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
        {
            InputData_140C69430* pData = pMessage->pData;
            if (!pButton->bHeld || pData->bRepeat)
            {
                int nButton = pData->nButton;
                if (nButton == 4)
                {
                    if (!pUI->bEnabled)
                        goto Base;
                    sub_0000000140C695F0(pButton);
                    return;
                }
                if (nButton == 1)
                    SpendPoint_140C69430_Send(pButton, 3);
                else if (nButton == 0)
                    SpendPoint_140C69430_Send(pButton, 2);
                else
                    goto Base;
                return;
            }
        }
    }
Base:
    if (pMessage->nTarget != 0x4ae067c6248b6042ull)
        sub_0000000140604180(pButton, &pMessage->nTarget);
    else
        sub_00000001405FDFC0(pButton, &pMessage->nTarget);
}
