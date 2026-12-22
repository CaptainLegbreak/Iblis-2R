
## 2r-5fe7 (claude), 2026-12-22 12:40:21Z

# 0x140433B30

EQUAL with a proposed entry in build/ltcg_dropped_args.json: 0x0000000140432AB0, argument 0 (counted from 0, rcx).
Evidence: the callee only stores rcx in its home slot, and that slot is overwritten with a coordinate on every path before it is read; neither of its two call sites needs it: 0x140433B30 leaves rcx holding whatever the call before it left.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
struct Game_140433B30
{
    unsigned char aUnknown00[0x106];
    unsigned char nField106;            // 0x106
};

struct Unit_140433B30
{
    int nType;                          // 0x00
    int nClassId;                       // 0x04
};

struct Event_140433B30
{
    void* aUnknown00[2];
    Unit_140433B30* pTarget;            // 0x10
};

struct QuestData_140433B30
{
    unsigned char bPending;             // 0x00
    unsigned char aUnknown01[0x53];
    unsigned char nField54;             // 0x54
    unsigned char nField55;             // 0x55
};

struct Quest_140433B30
{
    void* pCallbacks;                   // 0x00
    Game_140433B30* pGame;              // 0x08
    unsigned char aUnknown10[3];
    unsigned char nLastState;           // 0x13
    unsigned char aUnknown14[8];
    unsigned char nFlags;               // 0x1C
    unsigned char aUnknown1D[3];
    QuestData_140433B30 tData;          // 0x20
};

void sub_00000001404339A0();   // 0x00000001404339A0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140378CE0(Game_140433B30* pGame, int nType, void* pArg, void (*pfnVisit)());   // 0x0000000140378CE0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140432AB0(Quest_140433B30* pQuest, QuestData_140433B30* pData, Event_140433B30* pEvent);   // 0x0000000140432AB0

// On an event whose target is of class 367: resets the pending quest state for all players, then starts the follow-up
// step when the game's value at 0x106 is 1 and the quest is in the matching state.
// 0x0000000140433B30
void sub_0000000140433B30(Quest_140433B30* pQuest, Event_140433B30* pEvent)
{
    int nClassId = !pEvent->pTarget ? -1 : pEvent->pTarget->nClassId;
    if (static_cast<unsigned short>(nClassId) != 367)
        return;
    QuestData_140433B30* pData = &pQuest->tData;
    if (pData->bPending == 1)
    {
        pQuest->nFlags = 0;
        pQuest->nLastState = 1;
        sub_0000000140378CE0(pQuest->pGame, 0, nullptr, sub_00000001404339A0);
        pData->bPending = 0;
    }
    if (pQuest->pGame->nField106 == 1)
        return;
    if (pData->nField54 && !pData->nField55)
        sub_0000000140432AB0(pQuest, pData, pEvent);
}
```
