extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, size_t nSize);

extern unsigned char g_0000000141F17F70[0xDC10];   // 0x0000000141F17F70

// 0x00000001409A53C0
void sub_00000001409A53C0(void* pUnused, void** ppDest)
{
    memcpy(*ppDest, g_0000000141F17F70, 0xDC10);
}
