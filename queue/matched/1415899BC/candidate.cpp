void _mbsnbcpy_l(void* p1, void* p2, void* p3, int n4);   // 0x00000001415899C4
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001415899BC
void sub_00000001415899BC(void* p1, void* p2, void* p3)
{
    _mbsnbcpy_l(p1, p2, p3, 0);
}
