void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220
extern char g_0000000141EBBB40[];   // 0x0000000141EBBB40

// 0x00000001410352F0
void sub_00000001410352F0(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000141035220(pFirst, pSecond, pThird, 0x70, 1.0f, g_0000000141EBBB40);
}
