struct D2Record1409B56D0Strc
{
    unsigned char pad0x00[0x38];        // 0x00
    void* nField;                       // 0x38
};

// Returns a field of its record argument.
// 0x0000000140942A80
void* sub_0000000140942A80(D2Record1409B56D0Strc* pRecord)
{
    return pRecord->nField;
}
