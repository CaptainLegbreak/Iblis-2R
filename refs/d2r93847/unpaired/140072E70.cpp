// Dynamic initializer (stands for the compiler's ??__E symbol): the global blz string 0x142A13B30 starts empty
// (0x140076210 with capacity 0, then the terminator and the length); its destructor 0x141CADC50 is registered with atexit.

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nCapacity;                      // +0x10
    char aBuffer[16];                                  // +0x18
};

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210
extern LootFilterString g_0000000142A13B30;   // 0x0000000142A13B30
void sub_0000000141CADC50();   // 0x0000000141CADC50
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x0000000140072E70
void sub_0000000140072E70()
{
    sub_0000000140076210_Reserve(&g_0000000142A13B30, 0);
    g_0000000142A13B30.pData[0] = '\0';
    g_0000000142A13B30.nLength = 0;
    atexit(sub_0000000141CADC50);
}
