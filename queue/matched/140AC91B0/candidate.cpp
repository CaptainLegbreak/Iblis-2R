struct D2Record140AC91B0Strc
{
    unsigned char pad0x00[0x108];       // 0x00
    int nField;                         // 0x108
};

// Returns a field of its record argument.
// 0x0000000140AC91B0
int sub_0000000140AC91B0(D2Record140AC91B0Strc* pRecord)
{
    return pRecord->nField;
}
