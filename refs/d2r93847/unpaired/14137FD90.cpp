// The int at +0x51AA3C of the record 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x00[0x51AA3C];
    int nField51AA3C;                                    // +0x51AA3C
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70

// 0x000000014137FD90
int sub_000000014137FD90()
{
    return sub_000000014139DC70()->nField51AA3C;
}
