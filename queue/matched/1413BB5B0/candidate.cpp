struct D2Record1413BB5B0Strc
{
    unsigned char pad0x00[0x10];        // 0x00
    int nValue;                         // 0x10
    unsigned char pad0x14[0x20];        // 0x14
    int nSavedValue;                    // 0x34
};

// Copies the record's value at +0x10 to +0x34.
// 0x00000001413BB5B0
void sub_00000001413BB5B0(D2Record1413BB5B0Strc* pRecord)
{
    pRecord->nSavedValue = pRecord->nValue;
}
