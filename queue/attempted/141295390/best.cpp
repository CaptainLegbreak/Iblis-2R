void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0

struct Text { char aData[0x20]; };

struct StatsOwner
{
    char aPad[0xF8];
    const char* pName;
    unsigned long long nNameLength;

    Text* GetCategory(Text* pOut) const;
};

// 0x0000000141295390
Text* StatsOwner::GetCategory(Text* pOut) const
{
    if (nNameLength == 0)
        sub_000000014005CDB0(pOut, "Stats.Generic", 13);
    else
        sub_000000014005CDB0(pOut, pName, nNameLength);
    return pOut;
}
