void _wcstombs_l_helper(void* p1, void* p2, void* p3, int n4);   // 0x00000001415885C4
// iblis: differs only used here through its pointer-argument ABI

// 0x0000000141588A08
void sub_0000000141588A08(void* p1, void* p2, void* p3)
{
    _wcstombs_l_helper(p1, p2, p3, 0);
}
