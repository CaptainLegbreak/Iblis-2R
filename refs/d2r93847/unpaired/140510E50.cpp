// Stores the int at +0x08 of the record 0x14034AE40 returns for the unit, when there is one.

struct D2UnitStrc;

struct sub_000000014034AE40_Record
{
    char _unk0x00[0x08];
    int nField08;                                    // +0x08
};

sub_000000014034AE40_Record* sub_000000014034AE40(D2UnitStrc* pUnit);   // 0x000000014034AE40

// 0x0000000140510E50
void sub_0000000140510E50(D2UnitStrc* pUnit, int nValue)
{
    if (sub_000000014034AE40_Record* pRecord = sub_000000014034AE40(pUnit))
    {
        pRecord->nField08 = nValue;
    }
}
