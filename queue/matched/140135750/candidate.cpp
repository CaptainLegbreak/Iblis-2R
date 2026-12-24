struct D2Record140161990Strc
{
    unsigned char pad0x00[0x50];        // 0x00
    bool bFlag;                         // 0x50
};

// Sets the record's flag.
// 0x0000000140135750
void sub_0000000140135750(D2Record140161990Strc* pRecord)
{
    pRecord->bFlag = true;
}
