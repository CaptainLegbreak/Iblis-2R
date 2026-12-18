// Clears the flag at +0x1585 of the block 0x1400A8650 returns, and returns false.

struct sub_00000001400A8650_Block
{
    char _unk0x0000[0x1585];
    bool bFlag1585;                                  // +0x1585
};

sub_00000001400A8650_Block* sub_00000001400A8650();   // 0x00000001400A8650

// 0x00000001400A43E0
bool sub_00000001400A43E0()
{
    sub_00000001400A8650()->bFlag1585 = false;
    return false;
}
