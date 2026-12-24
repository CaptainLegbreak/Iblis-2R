void _mbschr_l(void* p1, void* p2, int n3);   // 0x00000001414FB1D8
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001414FB1D0
void sub_00000001414FB1D0(void* p1, void* p2)
{
    _mbschr_l(p1, p2, 0);
}
