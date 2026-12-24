struct D2Record141332E40Strc
{
    unsigned char pad0x00[0x38];        // 0x00
    unsigned short nField;              // 0x38
};

// Returns a field of its record argument, widened.
// 0x00000001412AC370
int sub_00000001412AC370(D2Record141332E40Strc* pRecord)
{
    return pRecord->nField;
}
