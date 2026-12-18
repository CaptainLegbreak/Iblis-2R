// Dynamic initializer (stands for the compiler's ??__E symbol): the global string 0x1429DEE70 = "Trade", with its destructor
// 0x141CA8450 registered through atexit.

typedef unsigned long long Size;

struct BlzString
{
    char* szData;                                    // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    char aBuffer[0x10];                              // +0x18

    void Assign(const char* szString, Size nLength);   // 0x0000000140076190
    // iblis: differs blz::string's (pointer, length) construction; the tree declares it with untyped arguments
};

extern BlzString g_00000001429DEE70;   // 0x00000001429DEE70
void sub_0000000141CA8450();   // 0x0000000141CA8450
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014006CAC0
void sub_000000014006CAC0()
{
    g_00000001429DEE70.Assign("Trade", 5);
    atexit(sub_0000000141CA8450);
}
