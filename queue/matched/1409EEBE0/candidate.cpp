void sub_00000001409D7BE0(void* p1, void* p2, void* p3, void* p4);   // 0x00000001409D7BE0
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001409EEBE0
void sub_00000001409EEBE0(void* p1, void* p2, void* p3)
{
    sub_00000001409D7BE0(p1, p2, p3, p3);
}
