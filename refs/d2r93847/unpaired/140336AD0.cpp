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
    const D2ClassSkillIds* pTable;
};
bool AssertClassSkillIndex(const D2IndexAssert* pCheck, ...); // 0x00000001402FDC20
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140336AD0
const short* IndexClassSkillId(const D2ClassSkillIds* pTable, unsigned long long nIndex)
{
    if (nIndex >= pTable->nCount)
    {
        const D2IndexAssert tCheck{&nIndex, pTable};
        if (AssertClassSkillIndex(&tCheck))
            __debugbreak();
    }
    return &pTable->pEntries[nIndex];
}
