// Forwarder: calls 0x1407E6050 on the block 0x1407E65A0 returns with the second argument and the first one's
// pointer. Written from the disassembly.

struct sub_00000001408208C0_Block;

sub_00000001408208C0_Block* sub_00000001407E65A0();   // 0x00000001407E65A0
void sub_00000001407E6050(sub_00000001408208C0_Block* pBlock, void* pSecond, void* pFirst);   // 0x00000001407E6050

// 0x00000001407EE340
void sub_00000001407EE340(void** ppFirst, void* pSecond)
{
    sub_00000001408208C0_Block* pBlock = sub_00000001407E65A0();
    sub_00000001407E6050(pBlock, pSecond, *ppFirst);
}
