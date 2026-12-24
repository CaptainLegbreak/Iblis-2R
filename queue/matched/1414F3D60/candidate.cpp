void common_fsopen(void* p1, void* p2, int n3);   // 0x00000001414F3B6C
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001414F3D60
void sub_00000001414F3D60(void* p1, void* p2)
{
    common_fsopen(p1, p2, 64);
}
