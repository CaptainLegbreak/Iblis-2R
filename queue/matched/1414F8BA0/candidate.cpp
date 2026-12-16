struct Entry_1414F8BA0
{
    long long nValue;
};

struct Object_1414F8BA0
{
    char pad00[0x08];
    unsigned int nLevel;                    // 0x08

    Entry_1414F8BA0 sub_00000001414F8BA0(unsigned long long nIndex) const;
};

extern long long g_0000000141D27638[];   // 0x0000000141D27638

// Picks the table entry for the smallest of nIndex, 6 and the object's level.
// 0x00000001414F8BA0
Entry_1414F8BA0 Object_1414F8BA0::sub_00000001414F8BA0(unsigned long long nIndex) const
{
    unsigned long long pValues[3] = { nIndex, 6, nLevel };
    const unsigned long long* pMin = pValues;
    for (const unsigned long long* p = pValues + 1; p != pValues + 3; ++p)
    {
        if (*p < *pMin)
        {
            pMin = p;
        }
    }
    Entry_1414F8BA0 tEntry;
    tEntry.nValue = g_0000000141D27638[*pMin];
    return tEntry;
}
