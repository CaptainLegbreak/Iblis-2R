void _mbsnbcpy_l(void* p1, void* p2, void* p3, int n4);   // 0x00000001414FB2A4
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001414FB29C
void sub_00000001414FB29C(void* p1, void* p2, void* p3)
{
    _mbsnbcpy_l(p1, p2, p3, 0);
}
