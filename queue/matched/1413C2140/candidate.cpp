struct D2Record141450780Strc
{
    unsigned char pad0x00[0x18];        // 0x00
    unsigned char nField;               // 0x18
};

// Returns a field of its record argument, widened.
// 0x00000001413C2140
int sub_00000001413C2140(D2Record141450780Strc* pRecord)
{
    return pRecord->nField;
}
