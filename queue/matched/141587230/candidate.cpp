void common_strtod_l(void* p1, void* p2, int n3);   // 0x00000001415870D8
// iblis: differs only used here through its pointer-argument ABI

// 0x0000000141587230
void sub_0000000141587230(void* p1, void* p2)
{
    common_strtod_l(p1, p2, 0);
}
