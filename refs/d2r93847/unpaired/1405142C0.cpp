// 0x00000001405142C0  D2Game\src\Quests\Quests.cpp
// From Iblis-Codex's QUESTS_AttachLevelChainRecord (1.14d 0x00545CD0); offsets from the D2R disassembly.

struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char pad0x000[0x106];
    unsigned char nDataFlag;            // +0x106
};

struct D2LevelsTxt
{
    char pad0x00[0x38];
    unsigned char nQuest;               // +0x38
};

extern int gbQuestDebug;   // 0x0000000142AAF4E0

int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataFlag, int nLevelId);   // 0x000000014032C4A0
int QUESTS_CreateChainRecord(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuestId);   // 0x0000000140514100
// Redirected by D2RLoader to D2RCore's WriteGameDebugMessageToConsole; the original callee is unknown.
void sub_0000000140514332_WriteGameDebugMessage(D2GameStrc* pGame, const char* szMessage, int nLength, int nColor);

// 0x00000001405142C0
void QUESTS_AttachLevelChainRecord(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int bDebug)
{
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (!nLevelId)
    {
        return;
    }

    const unsigned char nQuestId = DATATBLS_GetLevelsTxtRecord(pGame->nDataFlag, nLevelId)->nQuest;
    if (!nQuestId)
    {
        return;
    }

    if (bDebug)
    {
        if (QUESTS_CreateChainRecord(pGame, pUnit, nQuestId) != 0)
        {
            return;
        }
    }
    else
    {
        if (QUESTS_CreateChainRecord(pGame, pUnit, nQuestId) != 1)
        {
            return;
        }
    }

    if (gbQuestDebug)
    {
        sub_0000000140514332_WriteGameDebugMessage(pGame, "Error attaching to unit", 23, 4);
    }
}
