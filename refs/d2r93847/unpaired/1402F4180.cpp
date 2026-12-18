// Releases the stat list (0x1402F9EB0) unless it is null or flagged 0x80000000 in dwFlags (tail call).

struct D2UnitStrc;

struct D2StatListStrc
{
    D2UnitStrc* pUnit;                               // +0x00
    int dwOwnerType;                                 // +0x08
    char _unk0x0C[0x10];
    int dwFlags;                                     // +0x1C
};

void sub_00000001402F9EB0(unsigned char nDataFlag, D2StatListStrc* pStatList);   // 0x00000001402F9EB0

// 0x00000001402F4180
void sub_00000001402F4180(unsigned char nDataFlag, D2StatListStrc* pStatList)
{
    if (pStatList && !(pStatList->dwFlags & 0x80000000))
    {
        sub_00000001402F9EB0(nDataFlag, pStatList);
    }
}
