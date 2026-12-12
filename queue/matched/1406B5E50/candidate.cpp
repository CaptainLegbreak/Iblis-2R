struct D2Record1406B5E50Strc
{
    unsigned char pad0x00[0x5B5];       // 0x00
    unsigned char nField;               // 0x5B5
};

// Sets a member of its record argument to 0.
// 0x00000001406B5E50
void sub_00000001406B5E50(D2Record1406B5E50Strc* pRecord)
{
    pRecord->nField = 0;
}
