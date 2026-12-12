struct D2Record1409B56D0Strc
{
    unsigned char pad0x00[0x38];        // 0x00
    void* nField;                       // 0x38
};

// Returns a field of its record argument.
// 0x00000001409B56D0
void* sub_00000001409B56D0(D2Record1409B56D0Strc* pRecord)
{
    return pRecord->nField;
}
