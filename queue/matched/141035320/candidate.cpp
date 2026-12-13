void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220
extern char g_0000000141D382D0[];   // 0x0000000141D382D0

// 0x0000000141035320
void sub_0000000141035320(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000141035220(pFirst, pSecond, pThird, 0x100, 1.0f, g_0000000141D382D0);
}
