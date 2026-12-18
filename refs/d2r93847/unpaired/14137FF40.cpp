// The int at +0x50CFFC of the record 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x00[0x50CFFC];
    int nField50CFFC;                                    // +0x50CFFC
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70

// 0x000000014137FF40
int sub_000000014137FF40()
{
    return sub_000000014139DC70()->nField50CFFC;
}
