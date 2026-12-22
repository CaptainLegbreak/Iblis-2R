// Uses the player's skill entry for its current id: picks the best free entry, checks the id is one of the class
// record's eight, clamps the count to what is left and either resets the mode or runs the skill.
#include <stdint.h>

struct Game
{
    char _00[0x19000];
    uint8_t bFlag;   // 0x19000
};

struct PlayerInfo_1403CFEE0
{
    char _00[0xB0];
    int16_t nMax;        // 0xB0
    int16_t nCap;        // 0xB2
    char _B4[0x1C6 - 0xB4];
    int16_t nId;         // 0x1C6
    char _1C8[0x1D5 - 0x1C8];
    uint8_t nKind;       // 0x1D5
};

struct PlayerData_1403CFEE0
{
    PlayerInfo_1403CFEE0* pInfo;
};

struct Key_1403CFEE0
{
    int16_t nId;
};

struct Node_1403CFEE0
{
    Key_1403CFEE0* pKey;    // 0x00
    Node_1403CFEE0* pNext;  // 0x08
    char _10[0x34 - 0x10];
    uint8_t nCount;         // 0x34
    char _35[0x38 - 0x35];
    int nOrder;             // 0x38
    char _3C[0x44 - 0x3C];
    int nSlot;              // 0x44
    char _48[0x4C - 0x48];
    int bBusy;              // 0x4C
};

struct List_1403CFEE0
{
    Node_1403CFEE0* pHead;
};

struct Unit
{
    int type;                          // 0x00
    unsigned int classId;              // 0x04
    char _08[0x10 - 0x08];
    PlayerData_1403CFEE0* pPlayerData; // 0x10
    char _18[0x100 - 0x18];
    List_1403CFEE0* pPath;             // 0x100
    char _108[0x1BD - 0x108];
    uint8_t tableIndex;                // 0x1BD
};

struct ClassRecord_1403CFEE0
{
    char _00[0x1C4];
    int16_t aIds[8];   // 0x1C4
};

struct Object_1403CF520;
struct Record_1403CF520;
int sub_00000001403CF520(Object_1403CF520* pThis, Record_1403CF520* pRecord);   // 0x00000001403CF520
struct Record_14006CAE0;
Record_14006CAE0* sub_000000014006CAE0(uint8_t nTable, int nClass);   // 0x000000014006CAE0
int UseSkill(Game* pGame, Unit* pUnit, uint8_t nMode, int nSkill, Unit* pTarget, int nX, int nY, uint8_t bFlag);   // 0x000000014042C430
void sub_000000014042C5B0(Game* pGame, Unit* pUnit, int nMode);   // 0x000000014042C5B0

static inline int MinI(int a, int b) { return a < b ? a : b; }
static inline int MaxI(int a, int b) { return a >= b ? a : b; }

// 0x00000001403CFEE0
bool sub_00000001403CFEE0(Game* pGame, Unit* pUnit)
{
    if (!pUnit)
        return false;

    PlayerInfo_1403CFEE0* pInfo = pUnit->pPlayerData->pInfo;
    int nMax = pInfo->nMax;
    int nCap = pInfo->nCap;
    int nUsed = sub_00000001403CF520((Object_1403CF520*)pGame, (Record_1403CF520*)pUnit);
    uint16_t nId = (uint16_t)pInfo->nId;

    if (!pUnit->pPath)
        return false;

    Node_1403CFEE0* pNode = pUnit->pPath->pHead;
    if (!pNode)
        return false;

    Node_1403CFEE0* pBest = nullptr;
    for (; pNode; pNode = pNode->pNext)
    {
        if ((uint16_t)pNode->pKey->nId != nId || pNode->bBusy)
            continue;

        if (!pBest)
            pBest = pNode;
        else if (pNode->nSlot == -1)
            pBest = pNode;
        else if (pBest->nSlot != -1 && pNode->nOrder > pBest->nOrder)
            pBest = pNode;
    }

    if (!pBest || pUnit->type != 1)
        return false;

    ClassRecord_1403CFEE0* pRecord = (ClassRecord_1403CFEE0*)sub_000000014006CAE0(pUnit->tableIndex, pUnit->classId);
    if (!pRecord)
        return false;

    for (int64_t i = 0; i < 8; ++i)
    {
        if ((uint16_t)pRecord->aIds[i] == nId)
        {
            int nCount = MinI(nCap - nUsed, nMax);
            nCount = MaxI(nCount, 0);

            if (nCount == 0)
            {
                pGame->bFlag = 0;
                sub_000000014042C5B0(pGame, pUnit, nCount + 0x19);
                return true;
            }

            pBest->nCount = (uint8_t)nCount;
            if (!UseSkill(pGame, pUnit, pInfo->nKind, pInfo->nId, nullptr, 0, 0, 0))
                return false;
            pGame->bFlag = 0;
            return true;
        }
    }
    return false;
}
