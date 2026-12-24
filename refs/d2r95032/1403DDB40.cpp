// Returns entry n-1 of the list (clamped to the record's limit and the list's last entry), or null.
struct Record_1403DDAC0
{
    int n00;                                // 0x00
    int nLimit;                             // 0x04
};
Record_1403DDAC0* sub_00000001402C4160(unsigned char nId1, unsigned char nId2);   // 0x00000001402C4160
// iblis: differs this unit declares it on its own view of the same types

struct Object_1403DDB40
{
    char unk0x000[0x104];
    unsigned char nId2;                     // 0x104
    char unk0x105;
    unsigned char nId1;                     // 0x106
};

struct Entry_1403DDB40 { char aData[0xE0]; };

struct List_1403DDB40
{
    char unk0x00[0x58];
    Entry_1403DDB40* pEntries;              // 0x58
    unsigned long long nEntries;            // 0x60
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param2_1403DDB40 { int value; };
// 0x00000001403DDB40
Entry_1403DDB40* sub_00000001403DDB40(Object_1403DDB40* pThis, List_1403DDB40* pList, Param2_1403DDB40 nIndex_p)
{
    int& nIndex = nIndex_p.value;
    Record_1403DDAC0* pRecord = sub_00000001402C4160(pThis->nId1, pThis->nId2);
    if (!pRecord || pRecord->nLimit <= 0 || nIndex <= 0)
        return 0;
    if (nIndex > pRecord->nLimit)
        nIndex = pRecord->nLimit;
    if (!pList->nEntries)
        return 0;
    unsigned long long nLast = pList->nEntries - 1;
    unsigned long long nWanted = static_cast<unsigned long long>(nIndex) - 1;
    return &pList->pEntries[nWanted < nLast ? nWanted : nLast];
}
