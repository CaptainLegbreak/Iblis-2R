#include "D2Assert.h"
// Returns the sound or missile of a monster's present mode when its animation has just reached the action frame, or
// -1. With bAdvance the monster remembers the last frame it checked, so that no action frame is missed or used twice.

struct MonsterData_140250150
{
    char _unk0x00[0x2C];
    int nLastFrame;                         // 0x2C
};

struct Unit_140250150
{
    int nType;                              // 0x00: 1 = monster
    int nClassId;                           // 0x04
    char _unk0x08[0x4];
    unsigned int nMode;                     // 0x0C
    MonsterData_140250150* pMonsterData;    // 0x10
    char _unk0x18[0x34];
    int nSequenceFrame;                     // 0x4C
    char _unk0x50[0xC];
    int nFrame;                             // 0x5C
    char _unk0x60[0xA];
    unsigned char nActionFrame;             // 0x6A
    char _unk0x6B[0x152];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400670E0;
struct Unit;

extern const int g_000000014163C810[];      // 0x000000014163C810

Record_1400670E0* sub_00000001400670E0(unsigned char nDataSet, int nClassId);   // 0x00000001400670E0
int sub_0000000140239B60(Unit* pUnit, int nFrame);                    // 0x0000000140239B60

inline MonsterData_140250150* GetMonsterData(const Unit_140250150* pUnit)
{
    if (!pUnit || pUnit->nType != 1)
        return nullptr;
    return pUnit->pMonsterData;
}

// 0x0000000140250150
int sub_0000000140250150(Unit_140250150* pUnit, int bAdvance)
{
    D2_ASSERT(pUnit);
    const unsigned int nMode = pUnit->nMode;
    if (bAdvance)
    {
        int nFrame;
        if (nMode == 14)
            nFrame = pUnit->nSequenceFrame >> 8;
        else
            nFrame = pUnit->nFrame >> 8;
        MonsterData_140250150* pData = GetMonsterData(pUnit);
        const int nLastFrame = pData->nLastFrame;
        pData->nLastFrame = nFrame;
        const int nActionFrame = pUnit->nActionFrame;
        if (nActionFrame == 0)
            return -1;
        if (nLastFrame == -1)
        {
            if (nActionFrame != 1 && nActionFrame != 2)
                return -1;
        }
        else
        {
            bool bFound = false;
            for (int i = nLastFrame + 1; i <= nFrame; ++i)
            {
                const int nEvent = sub_0000000140239B60((Unit*)pUnit, i);
                if (nEvent == 1 || nEvent == 2)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
                return -1;
        }
    }
    const int nOffset = g_000000014163C810[(int)nMode];
    if (nOffset == 0)
        return -1;
    const char* pRecord = (const char*)sub_00000001400670E0(pUnit->nDataSet, pUnit->nClassId);
    const short* pValue = (const short*)&pRecord[nOffset];
    return *pValue;
}
