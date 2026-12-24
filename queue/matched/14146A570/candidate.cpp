struct Entry_14146A570
{
    long long nValue;
};

struct Object_14146A570
{
    char pad00[0x08];
    unsigned int nLevel;                    // 0x08

    Entry_14146A570 sub_000000014146A570(unsigned long long nIndex) const;
};

extern long long g_0000000141C38428[];   // 0x0000000141C38428

// Picks the table entry for the smallest of nIndex, 6 and the object's level.
// 0x000000014146A570
Entry_14146A570 Object_14146A570::sub_000000014146A570(unsigned long long nIndex) const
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
    Entry_14146A570 tEntry;
    tEntry.nValue = g_0000000141C38428[*pMin];
    return tEntry;
}
