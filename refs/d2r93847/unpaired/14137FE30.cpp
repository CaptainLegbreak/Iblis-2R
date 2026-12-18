// Runs 0x1413BDE20 on the member at +0x51A930 of the block 0x14139DC70 returns, with the argument.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x51A930];
    char tMember51A930;                                  // +0x51A930
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BDE20(void* pMember, void* pArg);   // 0x00000001413BDE20

// 0x000000014137FE30
void sub_000000014137FE30(void* pArg)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413BDE20(&pRecord->tMember51A930, pArg);
}
