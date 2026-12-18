long sub_00000001412DE78C(const char* szString, char** pEnd, int nRadix);   // 0x00000001412DE78C
void sub_00000001400F8590(int nValue);   // 0x00000001400F8590

// 0x0000000140092490
void sub_0000000140092490(const char** pString)
{
    sub_00000001400F8590(sub_00000001412DE78C(*pString, nullptr, 10));
}
