void sub_00000001413048F0(void* a1, void* a2, unsigned char a3);   // 0x00000001413048F0

// 0x0000000141305BB0
void sub_0000000141305BB0(char* p1, void* p2, unsigned char* p3)
{
    sub_00000001413048F0(p1 + 0x8, p2, *p3);
}
