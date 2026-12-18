// Adapted from Iblis-Codex DATATBLS_GetSeqRecordFromUnit and DATATBLS_GetWeaponClassIndexFromUnit (1.14d), and
// D2MOO's Sequence.cpp (MIT).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;
struct D2InventoryStrc;
struct D2MonStatsTxt;

struct D2AnimSeqTxt
{
    unsigned char _unk0x00[2];
    unsigned char nMode;                             // +0x02
};

struct D2AnimSeqRecordStrc
{
    const D2AnimSeqTxt* pAnimSeqTxtRecord;           // +0x00
    unsigned int nSeqFramesCount;                    // +0x08
    unsigned int nFramesCount;                       // +0x0C
    unsigned int nValue;                             // +0x10
};

struct D2WeaponClassIndexStrc
{
    int nIndex;                                      // +0x00
    int nWeaponClass;                                // +0x04
};

extern D2AnimSeqRecordStrc* gPlayerWeaponsSequenceTable[];   // 0x0000000142386650
extern const D2WeaponClassIndexStrc gWeaponClassIndexTable[14];   // 0x0000000142386730

const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataFlag, int nMonsterId);   // 0x00000001400976E0
int sub_000000014033DBC0(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014033DBC0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
D2AnimSeqRecordStrc* sub_0000000140396FE0(unsigned char nDataFlag, int nSequence);   // 0x0000000140396FE0
void sub_00000001403B6E00(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int* pWeaponClass, int nMode, int a5);   // 0x00000001403B6E00

static __forceinline int DATATBLS_GetWeaponClassIndexFromUnit(D2UnitStrc* pUnit, int nMode)
{
    int nWeaponClass;
    sub_00000001403B6E00(pUnit, UNITS_GetInventory(pUnit, "D2Common\\src\\DataTbls\\Sequence.cpp", 1628), &nWeaponClass, nMode, 1);
    for (int i = 0; i < 14; ++i)
    {
        if (nWeaponClass == gWeaponClassIndexTable[i].nWeaponClass)
        {
            return gWeaponClassIndexTable[i].nIndex;
        }
    }
    return -1;
}

// 0x00000001403CB890
D2AnimSeqRecordStrc* DATATBLS_GetSeqRecordFromUnit(D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return nullptr;
    }

    const int nSequenceNum = sub_000000014033DBC0(pUnit, pSkill);
    if (nSequenceNum <= 0)
    {
        return nullptr;
    }

    const int nUnitType = UNITS_GetUnitType(pUnit);
    D2AnimSeqRecordStrc* pSeqRecord = nullptr;
    if (nUnitType == 0)
    {
        D2AnimSeqRecordStrc* pWeaponSequences = gPlayerWeaponsSequenceTable[nSequenceNum];
        const int nWClassIndex = DATATBLS_GetWeaponClassIndexFromUnit(pUnit, pWeaponSequences->pAnimSeqTxtRecord->nMode);
#line 1662 "D2Common\\src\\DataTbls\\Sequence.cpp"
        D2_ASSERT(nWClassIndex != -1);
        pSeqRecord = &pWeaponSequences[nWClassIndex];
    }
    else if (nUnitType == 1)
    {
        const int nClassId = UNITS_GetUnitClassId(pUnit, "D2Common\\src\\DataTbls\\Sequence.cpp", 1667);
        const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
        if (DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId))
        {
            pSeqRecord = sub_0000000140396FE0(UNITS_GetDataSet(pUnit), nSequenceNum);
        }
    }

    return pSeqRecord;
}
