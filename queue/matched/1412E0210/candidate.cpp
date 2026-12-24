struct D2Record14136EF10Strc
{
    unsigned char pad0x00[0x20];        // 0x00
    unsigned short nField;              // 0x20
};

// Returns a field of its record argument, widened.
// 0x00000001412E0210
int sub_00000001412E0210(D2Record14136EF10Strc* pRecord)
{
    return pRecord->nField;
}
