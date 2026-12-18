// Runs 0x140F49750 on the block at +0x1CDE0 of the settings buffer (0x140E21140) (tail call).

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F49750(unsigned char* pBlock);   // 0x0000000140F49750

// 0x0000000140677780
void sub_0000000140677780()
{
    sub_0000000140F49750(sub_0000000140E21140() + 0x1CDE0);
}
