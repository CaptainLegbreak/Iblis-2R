struct D2Record140C54A50Strc
{
    unsigned char pad0x00[0x20];        // 0x00
    unsigned char nField;               // 0x20
};

// Sets a member of its record argument to 1.
// 0x0000000140C54A50
void sub_0000000140C54A50(D2Record140C54A50Strc* pRecord)
{
    pRecord->nField = 1;
}
