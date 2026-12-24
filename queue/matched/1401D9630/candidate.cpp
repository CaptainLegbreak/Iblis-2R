struct D2Record14021CD60Strc
{
    unsigned char pad0x00[0x620];       // 0x00
    int nField;                         // 0x620
};

// Updates a member of its record argument (=) from argument 2.
// 0x00000001401D9630
void sub_00000001401D9630(D2Record14021CD60Strc* pRecord, int nValue)
{
    pRecord->nField = nValue;
}
