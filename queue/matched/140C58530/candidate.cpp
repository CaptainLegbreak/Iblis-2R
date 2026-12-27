// The statistics panel's messages: goes away when the graphics change, and closes on Escape, on the controller's back and
// menu buttons and on its first button while it is the shown one.
#include <string.h>
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
static UI* g_0000000141E076A8;   // 0x0000000141E076A8
static int g_PlayerIndex;   // 0x0000000141DD2314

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
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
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
void sub_0000000140C58530(StatsPanel_140C58530* pPanel, Message_140C58530* pMessage)
{
    const unsigned long long nStats = HashName("CharacterStatsPanelMessage");
    if (pMessage->nTarget == nStats)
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
    else if (pMessage->nTarget == HashName("InputMessage"))
    {
        InputData_140C58530* pData = (InputData_140C58530*)pMessage->pData;
        if (pMessage->nEvent == HashName("MouseMove"))
            sub_0000000140C5C240(pPanel, pData->nX, pData->nY);
        else if (pMessage->nEvent == HashName("ControllerActionBegin")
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
