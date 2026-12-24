void sub_0000000140FB0F50(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000140FB0F50
extern char g_0000000141C490F0[];   // 0x0000000141C490F0

// 0x0000000140FB1050
void sub_0000000140FB1050(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000140FB0F50(pFirst, pSecond, pThird, 0x100, 1.0f, g_0000000141C490F0);
}
