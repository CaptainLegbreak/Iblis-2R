void sub_00000001412A3FC0(void* a1, void* a2);   // 0x00000001412A3FC0

// 0x00000001412A53C0
void sub_00000001412A53C0(char* p1)
{
    sub_00000001412A3FC0(*(void**)(p1 + 0x8), *(void**)(p1 + 0x10));
}
