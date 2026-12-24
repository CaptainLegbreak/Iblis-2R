struct D2Record1413C1DD0Strc
{
    unsigned char pad0x00[0x30];        // 0x00
    bool bFlag : 1;                     // 0x30
};

// Returns the record's flag bit.
// 0x0000000141333A40
bool sub_0000000141333A40(const D2Record1413C1DD0Strc* pRecord)
{
    return pRecord->bFlag;
}
