// The pointer at +0x50CFE0 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x00[0x50CFE0];
    void* pField50CFE0;                                  // +0x50CFE0
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70

// 0x000000014137FFA0
void* sub_000000014137FFA0()
{
    return sub_000000014139DC70()->pField50CFE0;
}
