void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Text { char aData[0x20]; };

struct StatsOwner
{
    char aPad[0xF8];
    const char* pName;
    unsigned long long nNameLength;

    Text* GetCategory(Text* pOut) const;
};

// 0x000000014131B940
Text* StatsOwner::GetCategory(Text* pOut) const
{
    if (nNameLength == 0)
        sub_000000014005CDA0(pOut, "Stats.Generic", 13);
    else
        sub_000000014005CDA0(pOut, pName, nNameLength);
    return pOut;
}
