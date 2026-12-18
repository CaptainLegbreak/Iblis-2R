// Runs 0x140820190 on the member at +0x1570 of the block 0x1407E65A0 returns, with the argument.

struct sub_00000001408208C0_Block
{
    char _unk0x0000[0x1570];
    char tMember;                                    // +0x1570
};

sub_00000001408208C0_Block* sub_00000001407E65A0();   // 0x00000001407E65A0
void sub_0000000140820190(void* pMember, void* pArg);   // 0x0000000140820190

// 0x00000001408208C0
void sub_00000001408208C0(void* pArg)
{
    sub_00000001408208C0_Block* pBlock = sub_00000001407E65A0();
    sub_0000000140820190(&pBlock->tMember, pArg);
}
