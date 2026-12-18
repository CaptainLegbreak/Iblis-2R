// A global's dynamic initializer, written as a plain function: constructs the object at 0x14336F580 with its
// name and registers its destructor (0x141C83D00) with atexit.

struct sub_0000000140040240_Object;

void sub_0000000141293D40(sub_0000000140040240_Object* pObject, const char* szName);   // 0x0000000141293D40
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C83D00();   // 0x0000000141C83D00
extern sub_0000000140040240_Object g_000000014336F580;   // 0x000000014336F580

// 0x0000000140040240
void sub_0000000140040240()
{
    sub_0000000141293D40(&g_000000014336F580, "Log");
    atexit(sub_0000000141C83D00);
}
