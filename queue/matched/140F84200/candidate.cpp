struct D2Record140F84200Strc
{
    unsigned char pad0x00[0x60];        // 0x00
    float fValue;                       // 0x60
};

// Returns the record's float at +0x60.
// 0x0000000140F84200
float sub_0000000140F84200(D2Record140F84200Strc* pRecord)
{
    return pRecord->fValue;
}
