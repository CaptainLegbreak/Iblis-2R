struct D2UnitStrc_1401CDD80
{
    char aUnk000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};

struct Record_1401B75D0
{
    short nUnk00;                           // 0x00
    short nFirstFrom;                       // 0x02
    short nFirstTo;                         // 0x04
    short nSecondFrom;                      // 0x06
    short nSecondTo;                        // 0x08
    char aRest[0x44 - 0x0A];
};

Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001400E28D0(D2UnitStrc_1401CDD80* pUnit, int nUnused, int nIndex);   // 0x00000001400E28D0

// Applies sub_1400E28D0 to the unit for every index in the two ranges of record nRecord (data version from the unit).
// 0x00000001401CDD80
void sub_00000001401CDD80(D2UnitStrc_1401CDD80* pUnit, int nRecord)
{
    Record_1401B75D0* pRecord = sub_00000001401B75D0(pUnit ? pUnit->nVersion : 0, nRecord);
    if (!pRecord)
        return;

    int nFrom = pRecord->nFirstFrom;
    if (nFrom >= 0)
    {
        int nTo = pRecord->nFirstTo;
        if (nTo >= nFrom)
        {
            for (int i = nFrom; i <= nTo; ++i)
                sub_00000001400E28D0(pUnit, 0, i);
        }
    }

    nFrom = pRecord->nSecondFrom;
    if (nFrom >= 0)
    {
        int nTo = pRecord->nSecondTo;
        if (nTo >= nFrom)
        {
            for (int i = nFrom; i <= nTo; ++i)
                sub_00000001400E28D0(pUnit, 0, i);
        }
    }
}
