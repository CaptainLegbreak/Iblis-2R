struct D2Record1414F6060Strc
{
    unsigned char pad0x00[0x2C];        // 0x00
    unsigned char nField;               // 0x2C
};

// Returns a field of its record argument, widened.
// 0x0000000141467A30
int sub_0000000141467A30(D2Record1414F6060Strc* pRecord)
{
    return pRecord->nField;
}
