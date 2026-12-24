// noalias: the link had this function's body and knew that it changes nothing the caller reads
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct InputData_140CD6A10
{
    char pad00[4];
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    char pad0C[4];
    int nButton;                            // 0x10
};
struct Message_140CD6A10
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
};

struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
struct Widget;
struct StatsPanel_140CD6A10
{
    char pad000[0x248];
    bool bAdvanced;                         // 0x248
};
void sub_0000000140D041A0(void* pUnit);   // 0x0000000140D041A0
void sub_000000014015BEE0(int nMode, bool bFlag);   // 0x000000014015BEE0
// iblis: differs the same object under the type this unit uses
void sub_00000001400A1070(int, int);   // 0x00000001400A1070
void sub_0000000140CD94E0(StatsPanel_140CD6A10* pPanel, Message_140CD6A10* pMessage);   // 0x0000000140CD94E0
void sub_0000000140CDA890(StatsPanel_140CD6A10* pPanel, int nX, int nY);   // 0x0000000140CDA890
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

// The character stats panel's message handler: its own messages (refresh the player's stats, toggle the advanced
// view, close, page), mouse moves, and controller buttons 10 (refresh) and 5 (focus); then the widget handler.
// 0x0000000140CD6A10
void sub_0000000140CD6A10(StatsPanel_140CD6A10* pPanel, Message_140CD6A10* __restrict pMessage)
{
    unsigned long long nStats = sub_00000001400649B0("haracterStatsPanelMessage", 0xaf63fe4c86022652ull);
    unsigned long long nTarget = *(unsigned long long volatile*)&pMessage->nTarget;
    if (nTarget == nStats)
    {
        switch (pMessage->nEvent)
        {
        case 0x97c0052892bfcbc6ull:
            sub_0000000140D041A0(sub_0000000140073B10(g_PlayerIndex));
            break;
        case 0x659c5f150aee1f90ull:
        {
            bool bAdvanced = *(bool*)pMessage->pData;
            pPanel->bAdvanced = bAdvanced;
            sub_000000014015BEE0(!bAdvanced, true);
            break;
        }
        case 0x5e8250fb85d64c23ull:
            sub_00000001400A1070(2, 0);
            break;
        case 0x290e587494892995ull:
            sub_0000000140CD94E0(pPanel, pMessage);
            break;
        }
    }
    else if (nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
    {
        InputData_140CD6A10* pData = (InputData_140CD6A10*)pMessage->pData;
        if (pMessage->nEvent == sub_00000001400649B0("ouseMove", 0xaf64004c860229b8ull))
            sub_0000000140CDA890(pPanel, pData->nX, pData->nY);
        else if (pMessage->nEvent == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
            && !(g_0000000141EF6910 && g_0000000141EF6910->pending))
        {
            int nButton = pData->nButton;
            if (nButton == 10)
                sub_0000000140D041A0(sub_0000000140073B10(g_PlayerIndex));
            else if (nButton == 5)
                sub_000000014066E600((Object_140CC84C0*)pPanel);
            else
                goto Base;
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
        }
    }
Base:
    sub_00000001406678E0((Widget*)pPanel, pMessage);
}
