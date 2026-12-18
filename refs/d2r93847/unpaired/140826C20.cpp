// Runs 0x140825B20 on the member at +0x1688 of the block 0x1407E65A0 returns, with the argument.

struct sub_0000000140826C20_Block
{
    char _unk0x0000[0x1688];
    char tMember;                                    // +0x1688
};

sub_0000000140826C20_Block* sub_00000001407E65A0();   // 0x00000001407E65A0
void sub_0000000140825B20(void* pMember, void* pArg);   // 0x0000000140825B20

// 0x0000000140826C20
void sub_0000000140826C20(void* pArg)
{
    sub_0000000140826C20_Block* pBlock = sub_00000001407E65A0();
    sub_0000000140825B20(&pBlock->tMember, pArg);
}
