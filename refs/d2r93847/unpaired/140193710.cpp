// The fixed-point (11 fractional bits) value at +0x4 of the record 0x1401518E0 returns, as an integer; 0 when none.

struct sub_0000000140193710_Record
{
    int nUnknown0x00;                                // +0x00
    int nValue0x04;                                  // +0x04
    int nValue0x08;                                  // +0x08
    int nValue0x0C;                                  // +0x0C
};

sub_0000000140193710_Record* sub_00000001401518E0();   // 0x00000001401518E0

// 0x0000000140193710
int sub_0000000140193710()
{
    sub_0000000140193710_Record* pRecord = sub_00000001401518E0();
    if (pRecord)
    {
        return pRecord->nValue0x04 >> 11;
    }

    return 0;
}
