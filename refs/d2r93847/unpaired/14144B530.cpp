// The byte at +0x46B0 of the block 0x14144B3F0 returns.

struct sub_000000014144B3F0_Block
{
    char _unk0x0000[0x46B0];
    unsigned char nField46B0;                        // +0x46B0
};

sub_000000014144B3F0_Block* sub_000000014144B3F0();   // 0x000000014144B3F0

// 0x000000014144B530
unsigned char sub_000000014144B530()
{
    return sub_000000014144B3F0()->nField46B0;
}
