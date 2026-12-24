struct D2Record140A4B450Strc
{
    unsigned char pad0x00[0x44];        // 0x00
    unsigned char nField;               // 0x44
};

// Returns a field of its record argument, widened.
// 0x00000001409D8760
int sub_00000001409D8760(D2Record140A4B450Strc* pRecord)
{
    return pRecord->nField;
}
