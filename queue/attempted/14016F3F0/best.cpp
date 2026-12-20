struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char aUnknown008[0x1BD - 0x8];
    unsigned char nVersion;                 // 0x1BD
};

struct Record_14025BCE0
{
    char aUnknown000[0x11E];
    unsigned char nMinor;                   // 0x11E
    unsigned char nMajor;                   // 0x11F
};

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0

// Orders item ids by their records' (+0x11F, +0x11E) bytes, larger first. An id with no item record compares
// with whatever is in the locals, as the original leaves them uninitialised.
struct CompareItems_14016F3F0
{
    unsigned char nUnused;
};

// 0x000000014016F3F0
bool sub_000000014016F3F0(CompareItems_14016F3F0 tPred, const int& nItemA, const int& nItemB)
{
    Unit* pItemA = sub_000000014006DD30(nItemA, 4);
    Unit* pItemB = sub_000000014006DD30(nItemB, 4);

    unsigned char nMajorA, nMinorA;
    if (pItemA && pItemA->dwUnitType == 4)
    {
        if (Record_14025BCE0* pRecord = sub_000000014025BCE0(pItemA->nVersion, pItemA->dwClassId))
        {
            nMinorA = pRecord->nMinor;
            nMajorA = pRecord->nMajor;
        }
    }

    unsigned char nMajorB, nMinorB;
    if (pItemB && pItemB->dwUnitType == 4)
    {
        if (Record_14025BCE0* pRecord = sub_000000014025BCE0(pItemB->nVersion, pItemB->dwClassId))
        {
            nMinorB = pRecord->nMinor;
            nMajorB = pRecord->nMajor;
        }
    }

    if (nMajorA != nMajorB)
        return nMajorA > nMajorB;
    return nMinorA > nMinorB;
}
