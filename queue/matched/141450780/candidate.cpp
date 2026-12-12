struct D2Record141450780Strc
{
    unsigned char pad0x00[0x18];        // 0x00
    unsigned char nField;               // 0x18
};

// Returns a field of its record argument, widened.
// 0x0000000141450780
int sub_0000000141450780(D2Record141450780Strc* pRecord)
{
    return pRecord->nField;
}
