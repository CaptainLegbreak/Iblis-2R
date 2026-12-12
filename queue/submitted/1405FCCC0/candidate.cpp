void sub_00000001405FCC10(void* p1, int n2, unsigned char n3, unsigned char n4);   // 0x00000001405FCC10

// 0x00000001405FCCC0
void sub_00000001405FCCC0(void* p1, const unsigned char* pBytes)
{
    sub_00000001405FCC10(p1, 0, pBytes[0], pBytes[1]);
}
