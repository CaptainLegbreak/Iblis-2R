struct Block_1400FDFD0
{
    unsigned char aBytes[0x28];
};

void sub_000000014013AD90(Block_1400FDFD0 tBlock);   // 0x000000014013AD90

// 0x00000001400FDFD0
void sub_00000001400FDFD0(const Block_1400FDFD0* pBlock)
{
    Block_1400FDFD0 tBlock = *pBlock;
    sub_000000014013AD90(tBlock);
}
