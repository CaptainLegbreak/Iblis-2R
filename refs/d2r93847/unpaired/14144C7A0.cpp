// 0x000000014144C7A0  stores two values at +0x4590 and +0x4594 of the block 0x14144B3F0 returns
// Shape of the verified 0x14144B530 (a byte at +0x46B0 of the same block).

struct sub_000000014144C7A0_Block
{
    char _unk0x0000[0x4590];
    int nField4590;                                  // +0x4590
    int nField4594;                                  // +0x4594
};

void* sub_000000014144B3F0();   // 0x000000014144B3F0

// 0x000000014144C7A0
void sub_000000014144C7A0(int nValue4590, int nValue4594)
{
    ((sub_000000014144C7A0_Block*)sub_000000014144B3F0())->nField4590 = nValue4590;
    ((sub_000000014144C7A0_Block*)sub_000000014144B3F0())->nField4594 = nValue4594;
}
