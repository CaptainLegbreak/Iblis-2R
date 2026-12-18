// Runs 0x1413BEA40 on the member at +0x50D060 of the block 0x14139DC70 returns, with the argument.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D060];
    char tMember50D060;                                  // +0x50D060
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BEA40(void* pMember, void* pArg);   // 0x00000001413BEA40

// 0x0000000141420E00
void sub_0000000141420E00(void* pArg)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413BEA40(&pRecord->tMember50D060, pArg);
}
