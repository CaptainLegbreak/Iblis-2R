struct D2Record140F537A0Strc
{
    unsigned char pad0x00[0x38];        // 0x00
    unsigned char nField;               // 0x38
};

// Sets a member of its record argument to 1.
// 0x0000000140ECF470
void sub_0000000140ECF470(D2Record140F537A0Strc* pRecord)
{
    pRecord->nField = 1;
}
