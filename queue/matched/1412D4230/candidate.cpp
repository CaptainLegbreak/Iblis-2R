struct D2Record14135F000Strc
{
    unsigned char pad0x00[0x10];        // 0x00
    unsigned char nField;               // 0x10
};

// Returns a field of its record argument, widened.
// 0x00000001412D4230
int sub_00000001412D4230(D2Record14135F000Strc* pRecord)
{
    return pRecord->nField;
}
