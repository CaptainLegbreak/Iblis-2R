
#include <cstring>

extern unsigned char g_0000000141E28D00[0xDC10];   // 0x0000000141E28D00

// 0x0000000140932780
void sub_0000000140932780(void* pUnused, void** ppDest)
{
    memcpy(*ppDest, g_0000000141E28D00, 0xDC10);
}
