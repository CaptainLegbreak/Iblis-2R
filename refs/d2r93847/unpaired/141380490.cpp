// Runs 0x1413C01D0 on the member at +0x50D088 of the block 0x14139DC70 returns, with the argument.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D088];
    char tMember50D088;                                  // +0x50D088
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413C01D0(void* pMember, void* pArg);   // 0x00000001413C01D0

// 0x0000000141380490
void sub_0000000141380490(void* pArg)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413C01D0(&pRecord->tMember50D088, pArg);
}
