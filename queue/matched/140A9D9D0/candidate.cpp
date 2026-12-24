struct D2Record140B17760Strc
{
    unsigned char pad0x00[0x8];         // 0x00
    char nField;                        // 0x08
};

// Returns a field of its record argument, widened.
// 0x0000000140A9D9D0
int sub_0000000140A9D9D0(D2Record140B17760Strc* pRecord)
{
    return pRecord->nField;
}
