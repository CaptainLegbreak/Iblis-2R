void _mbspbrk_l(void* p1, void* p2, int n3);   // 0x00000001414FA380
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001414FA378
void sub_00000001414FA378(void* p1, void* p2)
{
    _mbspbrk_l(p1, p2, 0);
}
