struct Unit;
struct Game;
void sub_000000014033A6E0(Unit* unit, Game* game, unsigned short key);   // 0x000000014033A6E0

struct Node_14033A880
{
    int nType;                              // 0x00
    char pad04[0x11 - 0x04];
    unsigned char bReady;                   // 0x11
    char pad12[0x14 - 0x12];
    unsigned char bDone;                    // 0x14
    char pad15[0x310 - 0x15];
    Node_14033A880* pNext;                  // 0x310
};

struct GameView_14033A880
{
    char pad00[0x21D8];
    Node_14033A880** ppNodes;               // 0x21D8
};

struct Event_14033A880
{
    GameView_14033A880* pGame;              // 0x00
    char pad08[0x18 - 0x08];
    Unit* pUnit;                            // 0x18
    char pad20[0x28 - 0x20];
    short nEvent;                           // 0x28
    char pad2A[0x30 - 0x2A];
    unsigned short nId;                     // 0x30
};

// Marks the quest step for a control event: the event code is the quest key, given only for the matching controls.
// A button release on the first group also flags the first node of type 0x1F that is ready and not yet done.
// 0x000000014033A880
void sub_000000014033A880(void* pContext, Event_14033A880* pEvent)
{
    int nEvent = pEvent->nEvent;
    unsigned short nId = pEvent->nId;
    switch (nEvent)
    {
    case 0x200:
        if (nId == 0x4E2E)
            sub_000000014033A6E0(pEvent->pUnit, reinterpret_cast<Game*>(pEvent->pGame), nEvent);
        break;
    case 0x201:
        if ((unsigned short)(nId - 0x4E45) <= 2)
        {
            sub_000000014033A6E0(pEvent->pUnit, reinterpret_cast<Game*>(pEvent->pGame), nEvent);
            Node_14033A880** ppNodes = pEvent->pGame->ppNodes;
            if (ppNodes)
            {
                for (Node_14033A880* pNode = *ppNodes; pNode; pNode = pNode->pNext)
                {
                    if (pNode->nType == 0x1F)
                    {
                        if (!pNode->bDone && pNode->bReady)
                            pNode->bDone = 1;
                        return;
                    }
                }
            }
        }
        break;
    case 0x202:
        if ((unsigned short)(nId - 0x4E55) <= 2)
            sub_000000014033A6E0(pEvent->pUnit, reinterpret_cast<Game*>(pEvent->pGame), nEvent);
        break;
    case 0x203:
        if ((unsigned short)(nId - 0x4E61) <= 2)
            sub_000000014033A6E0(pEvent->pUnit, reinterpret_cast<Game*>(pEvent->pGame), nEvent);
        break;
    case 0x208:
        if (nId == 0x4E23)
            sub_000000014033A6E0(pEvent->pUnit, reinterpret_cast<Game*>(pEvent->pGame), nEvent);
        break;
    }
}
