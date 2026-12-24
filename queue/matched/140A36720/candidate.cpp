struct D2Record140AB0570Strc
{
    unsigned char pad0x00[0x18];        // 0x00
    int nField;                         // 0x18
};

// Returns a field of its record argument, widened.
// 0x0000000140A36720
__int64 sub_0000000140A36720(D2Record140AB0570Strc* pRecord)
{
    return pRecord->nField;
}
