// Copy-assigns a loot-filter string (skipping self-assignment); returns the target.

struct LootFilterString
{
    char* pData;                                     // +0x00
    unsigned long long nLength;                      // +0x08
};

void sub_0000000140080CF0_Assign(LootFilterString* pString, const char* pData, unsigned long long nLength);   // 0x0000000140080CF0

// 0x0000000140E81F60
LootFilterString* sub_0000000140E81F60(LootFilterString* pString, const LootFilterString* pOther)
{
    if (pString != pOther)
    {
        sub_0000000140080CF0_Assign(pString, pOther->pData, pOther->nLength);
    }

    return pString;
}
