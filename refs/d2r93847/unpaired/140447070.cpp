// 0x0000000140447070  D2Game\src\Monster\MonsterMode.cpp
// The treasure class a monster drops from, after Iblis-Codex's MONSTERMODE_DropTreasure (1.14d 0x005A6600), whose
// selection D2R moved into this helper: a superunique's own class (the record missing: the unique column), else the
// monstats column for its type (flag 0x200 has a column of its own, then champion 4, unique 8, regular). Terror
// Zones: with bTerrorized set, a terror column that is nonzero wins over the plain one. Returns the 16-bit id.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MonStatsTxt
{
    char _unk0x00[0xC0];
    unsigned short wTreasureClass[3][8];             // +0xC0  [difficulty]: regular, champion, unique, quest, the
                                                     //        terror regular, champion and unique, then flag 0x200's
};

struct D2SuperUniquesTxt
{
    char _unk0x00[0x2E];
    unsigned short wTC[3][2];                        // +0x2E  [difficulty]: plain, terror
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400976E0
int sub_000000014049A710(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014049A710
const D2SuperUniquesTxt* DATATBLS_GetSuperUniquesTxtRecord(unsigned int nDataSet, int nSuperUniqueId);   // 0x0000000140397220
bool sub_000000014038E870(D2UnitStrc*, unsigned int);   // 0x000000014038E870

// 0x0000000140447070
unsigned short sub_0000000140447070(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDifficulty, bool bTerrorized)
{
#line 383 "D2Game\\src\\Monster\\MonsterMode.cpp"
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, (short)UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
#line 384 "D2Game\\src\\Monster\\MonsterMode.cpp"
    D2_ASSERT(pMonStatsTxtRecord);

    const int nSuperUniqueId = sub_000000014049A710(pGame, pUnit);
    if (nSuperUniqueId != -1)
    {
        const D2SuperUniquesTxt* pSuperUniquesTxtRecord = DATATBLS_GetSuperUniquesTxtRecord(pGame->nDataSet, nSuperUniqueId);
        if (!pSuperUniquesTxtRecord)
        {
            if (bTerrorized && pMonStatsTxtRecord->wTreasureClass[nDifficulty][6])
            {
                return pMonStatsTxtRecord->wTreasureClass[nDifficulty][6];
            }

            return pMonStatsTxtRecord->wTreasureClass[nDifficulty][2];
        }

        if (bTerrorized && pSuperUniquesTxtRecord->wTC[nDifficulty][1])
        {
            return pSuperUniquesTxtRecord->wTC[nDifficulty][1];
        }

        return pSuperUniquesTxtRecord->wTC[nDifficulty][0];
    }

    if (sub_000000014038E870(pUnit, 0x200))
    {
        return pMonStatsTxtRecord->wTreasureClass[nDifficulty][7];
    }

    if (sub_000000014038E870(pUnit, 4))
    {
        if (bTerrorized && pMonStatsTxtRecord->wTreasureClass[nDifficulty][5])
        {
            return pMonStatsTxtRecord->wTreasureClass[nDifficulty][5];
        }

        return pMonStatsTxtRecord->wTreasureClass[nDifficulty][1];
    }

    if (sub_000000014038E870(pUnit, 8))
    {
        if (bTerrorized && pMonStatsTxtRecord->wTreasureClass[nDifficulty][6])
        {
            return pMonStatsTxtRecord->wTreasureClass[nDifficulty][6];
        }

        return pMonStatsTxtRecord->wTreasureClass[nDifficulty][2];
    }

    if (bTerrorized && pMonStatsTxtRecord->wTreasureClass[nDifficulty][4])
    {
        return pMonStatsTxtRecord->wTreasureClass[nDifficulty][4];
    }

    return pMonStatsTxtRecord->wTreasureClass[nDifficulty][0];
}
