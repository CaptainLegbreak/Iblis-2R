// The pointer at +0x50CFD8 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x00[0x50CFD8];
    void* pField50CFD8;                                  // +0x50CFD8
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70

// 0x000000014137FF60
void* sub_000000014137FF60()
{
    return sub_000000014139DC70()->pField50CFD8;
}
