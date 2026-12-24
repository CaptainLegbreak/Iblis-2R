struct Unit
{
    char aUnk000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};

struct Record_140180910
{
    short nUnk00;                           // 0x00
    short nFirstFrom;                       // 0x02
    short nFirstTo;                         // 0x04
    short nSecondFrom;                      // 0x06
    short nSecondTo;                        // 0x08
    char aRest[0x44 - 0x0A];
};

Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_00000001400CB260(Unit*u,int unused,int id);   // 0x00000001400CB260

// Applies sub_1400CB260 to the unit for every index in the two ranges of record nRecord (data version from the unit).
// 0x000000014018B8D0
void sub_000000014018B8D0(Unit* pUnit, int nRecord)
{
    Record_140180910* pRecord = sub_0000000140180910(pUnit ? pUnit->nVersion : 0, nRecord);
    if (!pRecord)
        return;

    int nFrom = pRecord->nFirstFrom;
    if (nFrom >= 0)
    {
        int nTo = pRecord->nFirstTo;
        if (nTo >= nFrom)
        {
            for (int i = nFrom; i <= nTo; ++i)
                sub_00000001400CB260(pUnit, 0, i);
        }
    }

    nFrom = pRecord->nSecondFrom;
    if (nFrom >= 0)
    {
        int nTo = pRecord->nSecondTo;
        if (nTo >= nFrom)
        {
            for (int i = nFrom; i <= nTo; ++i)
                sub_00000001400CB260(pUnit, 0, i);
        }
    }
}
