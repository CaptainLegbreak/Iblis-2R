struct D2Record141175960Strc
{
    unsigned char pad0x00[0x10];        // 0x00
    bool bFlag : 1;                     // 0x10
};

// Returns the record's flag bit.
// 0x0000000141175960
bool sub_0000000141175960(const D2Record141175960Strc* pRecord)
{
    return pRecord->bFlag;
}
