void sub_00000001409C53C0(void* a1, int a2);   // 0x00000001409C53C0

// 0x00000001409C5270
void sub_00000001409C5270(char* p1, void* p2, int p3)
{
    sub_00000001409C53C0(*(void**)(p1 + 0x10), p3);
}
