struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char aUnknown008[0x1BD - 0x8];
    unsigned char nVersion;                 // 0x1BD
};

struct Record_140214DE0
{
    char aUnknown000[0x11E];
    unsigned char nMinor;                   // 0x11E
    unsigned char nMajor;                   // 0x11F
};

Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0

// Orders item ids by their records' (+0x11F, +0x11E) bytes, larger first. An id with no item record compares
// with whatever is in the locals, as the original leaves them uninitialised.
struct Tier
{
    unsigned char nMajor;
    unsigned char nMinor;
};
struct CompareItems_140140CC0
{
    void* pUnused;
};

// 0x0000000140140CC0
bool sub_0000000140140CC0(CompareItems_140140CC0 tPred, const int& nItemA, const int& nItemB)
{
    Unit* pItemA = sub_0000000140067470(nItemA, 4);
    Unit* pItemB = sub_0000000140067470(nItemB, 4);

    Tier tA;
    Record_140214DE0* pRecordA;
    if (pItemA && pItemA->dwUnitType == 4 && (pRecordA = sub_0000000140214DE0(pItemA->nVersion, pItemA->dwClassId)) != nullptr)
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
    Record_140214DE0* pRecordB;
    if (pItemB && pItemB->dwUnitType == 4 && (pRecordB = sub_0000000140214DE0(pItemB->nVersion, pItemB->dwClassId)) != nullptr)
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
