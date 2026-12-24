struct D2Record141560050Strc
{
    unsigned char pad0x00[0x18];        // 0x00
    unsigned short nField;              // 0x18
};

// Returns a field of its record argument, widened.
// 0x00000001414D1A10
int sub_00000001414D1A10(D2Record141560050Strc* pRecord)
{
    return pRecord->nField;
}
