// The int at +0x50CFF8 of the record 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x00[0x50CFF8];
    int nField50CFF8;                                    // +0x50CFF8
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70

// 0x000000014137FFC0
int sub_000000014137FFC0()
{
    return sub_000000014139DC70()->nField50CFF8;
}
