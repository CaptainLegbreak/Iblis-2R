struct sub_00000001402C2AC0_Entry
{
    unsigned char pad0[0x10];
    int nValue;
    unsigned char pad14[0xA];
    unsigned char nLow : 5;
    bool bUsed : 1;
    bool bOther : 1;
    unsigned char nHigh : 1;
    unsigned char pad1F;
};

struct sub_00000001402C2AC0_Map
{
    unsigned int nCount;
    unsigned long long nEntries;
};

sub_00000001402C2AC0_Entry** sub_0000000140069470(sub_00000001402C2AC0_Map* pMap, sub_00000001402C2AC0_Entry** ppOut, const void* pKey); // 0x0000000140069470

inline sub_00000001402C2AC0_Entry* End(const sub_00000001402C2AC0_Map* pMap)
{
    return (sub_00000001402C2AC0_Entry*)(pMap->nEntries & 0xFFFFFFFFFFFFull) + pMap->nCount;
}

// 0x00000001402C2AC0
int sub_00000001402C2AC0(sub_00000001402C2AC0_Map* pMap, const void* pKey)
{
    sub_00000001402C2AC0_Entry* pFound;
    sub_00000001402C2AC0_Entry** ppIt = sub_0000000140069470(pMap, &pFound, pKey);
    if (*ppIt != End(pMap) && (*ppIt)->bUsed)
        return (*ppIt)->nValue;
    return 0;
}
