// Dynamic initializer (stands for the compiler's ??__E symbol): the global blz string 0x1429DE558 starts empty
// (0x140076210 with capacity 0, then the terminator and the length); its destructor 0x141CA7B30 is registered with atexit.

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nCapacity;                      // +0x10
    char aBuffer[16];                                  // +0x18
};

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210
extern LootFilterString g_00000001429DE558;   // 0x00000001429DE558
void sub_0000000141CA7B30();   // 0x0000000141CA7B30
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014006C130
void sub_000000014006C130()
{
    sub_0000000140076210_Reserve(&g_00000001429DE558, 0);
    g_00000001429DE558.pData[0] = '\0';
    g_00000001429DE558.nLength = 0;
    atexit(sub_0000000141CA7B30);
}
