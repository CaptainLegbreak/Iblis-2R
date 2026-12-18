// The slot of the table for the index at +0x340 of the record 0x140E289B0 returns.

struct sub_0000000140ED75B0_Record
{
    char _unk0x00[0x340];
    unsigned int nIndex;                             // +0x340
};

sub_0000000140ED75B0_Record* sub_0000000140E289B0();   // 0x0000000140E289B0

// 0x0000000140ED75B0
void** sub_0000000140ED75B0(void** pTable)
{
    return &pTable[sub_0000000140E289B0()->nIndex];
}
