// Dynamic initializer (stands for the compiler's ??__E symbol): constructs the global 0x143BF6D40 from the empty
// string with an allocator tag, then registers its destructor 0x141CAD240 with atexit.

struct sub_0000000140072120_Object;
struct sub_0000000140072120_Allocator
{
};

extern const char gszEmptyAssertText[];   // 0x0000000141CB7F00
extern sub_0000000140072120_Object g_0000000143BF6D40;   // 0x0000000143BF6D40
void sub_000000014017D9D0(sub_0000000140072120_Object* pObject, const char* szText, const sub_0000000140072120_Allocator& tAllocator);   // 0x000000014017D9D0
void sub_0000000141CAD240();   // 0x0000000141CAD240
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x0000000140072120
void sub_0000000140072120()
{
    sub_000000014017D9D0(&g_0000000143BF6D40, gszEmptyAssertText, sub_0000000140072120_Allocator());
    atexit(sub_0000000141CAD240);
}
