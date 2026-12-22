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
struct Tier
{
    unsigned char nMajor;
    unsigned char nMinor;
};
struct CompareItems_14016F3F0
{
    void* pUnused;
};

// 0x000000014016F3F0
bool sub_000000014016F3F0(CompareItems_14016F3F0 tPred, const int& nItemA, const int& nItemB)
{
    Unit* pItemA = sub_000000014006DD30(nItemA, 4);
    Unit* pItemB = sub_000000014006DD30(nItemB, 4);

    Tier tA;
    Record_14025BCE0* pRecordA;
    if (pItemA && pItemA->dwUnitType == 4 && (pRecordA = sub_000000014025BCE0(pItemA->nVersion, pItemA->dwClassId)) != nullptr)
    {
        tA.nMinor = pRecordA->nMinor;
        tA.nMajor = pRecordA->nMajor;
    }
    else
    {
        tA.nMajor = *reinterpret_cast<volatile unsigned char*>(&tPred);
        tA.nMinor = *reinterpret_cast<volatile unsigned char*>(&tPred);
    }

    Tier tB;
    Record_14025BCE0* pRecordB;
    if (pItemB && pItemB->dwUnitType == 4 && (pRecordB = sub_000000014025BCE0(pItemB->nVersion, pItemB->dwClassId)) != nullptr)
    {
        const Tier tRead = { pRecordB->nMajor, pRecordB->nMinor };
        tB = tRead;
    }
    else
    {
        tB.nMajor = *reinterpret_cast<volatile unsigned char*>(&tPred);
        tB.nMinor = *reinterpret_cast<volatile unsigned char*>(&tPred);
    }

    if (tA.nMajor != tB.nMajor)
        return tA.nMajor > tB.nMajor;
    return tA.nMinor > tB.nMinor;
}
