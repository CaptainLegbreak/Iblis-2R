// Dispatches an event to the handler for the target's class: looks up the target's record (by id for a type-3
// target, else id 0) and calls the class's handler from the table when the class is 1 to 70.
struct Game_140404C70
{
    char pad000[0x106];
    unsigned char nVersion;     // 0x106
};

struct Target_140404C70
{
    int nType;                  // 0x00
    int nId;                    // 0x04
};

struct Record_140404C70
{
    char pad00[0x2E];
    short nClass;               // 0x2E
};

void* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730
// iblis: differs the first argument is the game's table version byte and the record is read through its own type here

typedef void (*Handler_140404C70)(Game_140404C70* pGame, Target_140404C70* pTarget, void* pEvent);
extern Handler_140404C70 const g_000000014164DB40[];   // 0x000000014164DB40

// 0x0000000140404C70
void sub_0000000140404C70(Game_140404C70* pGame, Target_140404C70* pTarget, void* pEvent)
{
    int nId = (pTarget && pTarget->nType == 3) ? pTarget->nId : 0;
    Record_140404C70* pRecord = static_cast<Record_140404C70*>(sub_00000001400DD730(pGame->nVersion, nId));
    if (pRecord)
    {
        short nClass = pRecord->nClass;
        if (nClass >= 1 && nClass <= 70)
            g_000000014164DB40[nClass](pGame, pTarget, pEvent);
    }
}
