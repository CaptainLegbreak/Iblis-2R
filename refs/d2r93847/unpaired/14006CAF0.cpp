// Dynamic initializer (stands for the compiler's ??__E symbol): the global string 0x1429DEE40 = "Game Chat", with its destructor
// 0x141CA8490 registered through atexit.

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

extern BlzString g_00000001429DEE40;   // 0x00000001429DEE40
void sub_0000000141CA8490();   // 0x0000000141CA8490
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014006CAF0
void sub_000000014006CAF0()
{
    g_00000001429DEE40.Assign("Game Chat", 9);
    atexit(sub_0000000141CA8490);
}
