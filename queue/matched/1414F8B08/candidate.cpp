void common_strtod_l(void* p1, void* p2, int n3);   // 0x00000001414F8A60
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001414F8B08
void sub_00000001414F8B08(void* p1, void* p2)
{
    common_strtod_l(p1, p2, 0);
}
