struct D2Record14021CD60Strc
{
    unsigned char pad0x00[0x620];       // 0x00
    int nField;                         // 0x620
};

// Updates a member of its record argument (=) from argument 2.
// 0x000000014021CD60
void sub_000000014021CD60(D2Record14021CD60Strc* pRecord, int nValue)
{
    pRecord->nField = nValue;
}
