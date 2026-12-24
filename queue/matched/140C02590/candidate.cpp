struct D2Record140C7DEC0Strc
{
    unsigned char pad0x00[0x68];        // 0x00
    unsigned char nField;               // 0x68
};

// Sets a member of its record argument to 1.
// 0x0000000140C02590
void sub_0000000140C02590(D2Record140C7DEC0Strc* pRecord)
{
    pRecord->nField = 1;
}
