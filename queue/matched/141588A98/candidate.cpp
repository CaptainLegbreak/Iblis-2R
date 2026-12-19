void _mbspbrk_l(void* p1, void* p2, int n3);   // 0x0000000141588AA0
// iblis: differs only used here through its pointer-argument ABI

// 0x0000000141588A98
void sub_0000000141588A98(void* p1, void* p2)
{
    _mbspbrk_l(p1, p2, 0);
}
