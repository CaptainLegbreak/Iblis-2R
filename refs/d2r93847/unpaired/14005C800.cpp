// Dynamic initializer (stands for the compiler's ??__E symbol): the global blz string 0x1429D4110 starts empty
// (0x140076210 with capacity 0, then the terminator and the length); its destructor 0x141C99BD0 is registered with atexit.

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nCapacity;                      // +0x10
    char aBuffer[16];                                  // +0x18
};

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210
extern LootFilterString g_00000001429D4110;   // 0x00000001429D4110
void sub_0000000141C99BD0();   // 0x0000000141C99BD0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014005C800
void sub_000000014005C800()
{
    sub_0000000140076210_Reserve(&g_00000001429D4110, 0);
    g_00000001429D4110.pData[0] = '\0';
    g_00000001429D4110.nLength = 0;
    atexit(sub_0000000141C99BD0);
}
