struct D2Record1413715D0Strc
{
    unsigned char pad0x00[0x48];        // 0x00
    unsigned char nField;               // 0x48
};

// Sets a member of its record argument to 1.
// 0x00000001413715D0
void sub_00000001413715D0(D2Record1413715D0Strc* pRecord)
{
    pRecord->nField = 1;
}
