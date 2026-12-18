#include "D2Assert.h"

struct D2ClassSkillCounts
{
    const int* pEntries;
    unsigned long long nCount;
};
struct D2ClassSkillIds
{
    const short* pEntries;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x11D0];
    D2ClassSkillCounts tCounts;
    unsigned char pad11E0[8];
    int nHighestClassSkillCount;
    unsigned char pad11EC[4];
    D2ClassSkillIds tIds;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
const int* IndexClassSkillCount(const D2ClassSkillCounts* pCounts, unsigned long long nIndex); // 0x0000000140336B20
const short* IndexClassSkillId(const D2ClassSkillIds* pIds, unsigned long long nIndex); // 0x0000000140336AD0
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x000000014033DDE0
int SKILLS_GetClassSkillId(unsigned char nDataSet, int nClassId, int nPosition)
{
#line 4751 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT(nClassId >= 0 && nClassId < 8);
    if (nClassId < 0 || nClassId >= 8)
        return -1;
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
#line 4757 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT(nPosition >= 0 && nPosition < *IndexClassSkillCount(&pTables->tCounts, nClassId));
    if (nPosition < 0 || nPosition >= *IndexClassSkillCount(&pTables->tCounts, nClassId))
        return -1;
    const int nIndex = nClassId * pTables->nHighestClassSkillCount + nPosition;
    return *IndexClassSkillId(&pTables->tIds, nIndex);
}
