void _mbtowc_l(void* p1, void* p2, void* p3, int n4);   // 0x0000000141508D70
// iblis: differs only used here through its pointer-argument ABI

// 0x0000000141508EF0
void sub_0000000141508EF0(void* p1, void* p2, void* p3)
{
    _mbtowc_l(p1, p2, p3, 0);
}
