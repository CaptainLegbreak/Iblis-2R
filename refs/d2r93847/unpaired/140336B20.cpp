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
struct D2IndexAssert
{
    const unsigned long long* pIndex;
    const D2ClassSkillCounts* pTable;
};
bool AssertClassSkillIndex(const D2IndexAssert* pCheck, ...); // 0x0000000140176B30
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140336B20
const int* IndexClassSkillCount(const D2ClassSkillCounts* pTable, unsigned long long nIndex)
{
    if (nIndex >= pTable->nCount)
    {
        const D2IndexAssert tCheck{&nIndex, pTable};
        if (AssertClassSkillIndex(&tCheck))
            __debugbreak();
    }
    return &pTable->pEntries[nIndex];
}
