extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001412D3660
void sub_0000000140A0E420(void* pState);   // 0x0000000140A0E420
extern char g_00000001434C4090[0x708];   // 0x00000001434C4090

// 0x00000001409FC8F0
void sub_00000001409FC8F0(const void* pSource)
{
    memcpy(g_00000001434C4090, pSource, 0x708);
    sub_0000000140A0E420(g_00000001434C4090);
}
