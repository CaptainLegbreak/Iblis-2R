struct D2Record1413335D0Strc
{
    unsigned char pad0x00[0x64];        // 0x00
    unsigned char nField;               // 0x64
};

// Returns a field of its record argument, widened.
// 0x00000001412ACB00
int sub_00000001412ACB00(D2Record1413335D0Strc* pRecord)
{
    return pRecord->nField;
}
