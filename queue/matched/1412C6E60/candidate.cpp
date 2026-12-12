struct D2Record1412C6E60Strc
{
    unsigned char pad0x00[0x8];         // 0x00
    unsigned char nField;               // 0x08
};

// Returns a field of its record argument, widened.
// 0x00000001412C6E60
int sub_00000001412C6E60(D2Record1412C6E60Strc* pRecord)
{
    return pRecord->nField;
}
