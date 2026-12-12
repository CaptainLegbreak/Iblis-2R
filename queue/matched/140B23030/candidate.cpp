struct D2Record140B23030Strc
{
    unsigned char pad0x00[0x20];        // 0x00
    int nField;                         // 0x20
};

// Increments a counter in its record argument.
// 0x0000000140B23030
void sub_0000000140B23030(D2Record140B23030Strc* pRecord)
{
    ++pRecord->nField;
}
