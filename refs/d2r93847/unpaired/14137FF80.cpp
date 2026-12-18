// The int at +0x50CFF0 of the record 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x00[0x50CFF0];
    int nField50CFF0;                                    // +0x50CFF0
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70

// 0x000000014137FF80
int sub_000000014137FF80()
{
    return sub_000000014139DC70()->nField50CFF0;
}
