struct D2Record1412C6E60Strc
{
    unsigned char pad0x00[0x8];         // 0x00
    unsigned char nField;               // 0x08
};

// Returns a field of its record argument, widened.
// 0x0000000141242310
int sub_0000000141242310(D2Record1412C6E60Strc* pRecord)
{
    return pRecord->nField;
}
