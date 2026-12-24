// noalias: the link had this function's body and knew that it changes nothing the caller reads
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct InputData_140C58530
{
    char pad00[4];
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    char pad0C[4];
    int nButton;                            // 0x10
};
struct Message_140C58530
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
};

struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct Widget;
struct StatsPanel_140C58530
{
    char pad000[0x248];
    bool bAdvanced;                         // 0x248
};
void sub_0000000140C81E10(void* pUnit);   // 0x0000000140C81E10
void sub_0000000140130EC0(int nMode, bool bFlag);   // 0x0000000140130EC0
// iblis: differs the same object under the type this unit uses
void sub_00000001400909B0(int, int);   // 0x00000001400909B0
void sub_0000000140C5AE50(StatsPanel_140C58530* pPanel, Message_140C58530* pMessage);   // 0x0000000140C5AE50
void sub_0000000140C5C240(StatsPanel_140C58530* pPanel, int nX, int nY);   // 0x0000000140C5C240
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0

// The character stats panel's message handler: its own messages (refresh the player's stats, toggle the advanced
// view, close, page), mouse moves, and controller buttons 10 (refresh) and 5 (focus); then the widget handler.
// 0x0000000140C58530
void sub_0000000140C58530(StatsPanel_140C58530* pPanel, Message_140C58530* __restrict pMessage)
{
    unsigned long long nStats = sub_000000014005FAB0("haracterStatsPanelMessage", 0xaf63fe4c86022652ull);
    unsigned long long nTarget = *(unsigned long long volatile*)&pMessage->nTarget;
    if (nTarget == nStats)
    {
        switch (pMessage->nEvent)
        {
        case 0x97c0052892bfcbc6ull:
            sub_0000000140C81E10(sub_000000014006B290(g_PlayerIndex));
            break;
        case 0x659c5f150aee1f90ull:
        {
            bool bAdvanced = *(bool*)pMessage->pData;
            pPanel->bAdvanced = bAdvanced;
            sub_0000000140130EC0(!bAdvanced, true);
            break;
        }
        case 0x5e8250fb85d64c23ull:
            sub_00000001400909B0(2, 0);
            break;
        case 0x290e587494892995ull:
            sub_0000000140C5AE50(pPanel, pMessage);
            break;
        }
    }
    else if (nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull))
    {
        InputData_140C58530* pData = (InputData_140C58530*)pMessage->pData;
        if (pMessage->nEvent == sub_000000014005FAB0("ouseMove", 0xaf64004c860229b8ull))
            sub_0000000140C5C240(pPanel, pData->nX, pData->nY);
        else if (pMessage->nEvent == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
            && !(g_0000000141E076A8 && g_0000000141E076A8->pending))
        {
            int nButton = pData->nButton;
            if (nButton == 10)
                sub_0000000140C81E10(sub_000000014006B290(g_PlayerIndex));
            else if (nButton == 5)
                sub_00000001405FECC0((Object_140C4D2B0*)pPanel);
            else
                goto Base;
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
        }
    }
Base:
    sub_00000001405F7FA0((Widget*)pPanel, pMessage);
}
