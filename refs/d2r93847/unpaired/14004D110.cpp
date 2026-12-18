// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434F3B40 and
// registers its destructor (0x141C8C770) with atexit.

struct sub_000000014004D110_Object;

void sub_0000000140D906A0(sub_000000014004D110_Object* pObject);   // 0x0000000140D906A0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8C770();   // 0x0000000141C8C770
extern sub_000000014004D110_Object g_00000001434F3B40;   // 0x00000001434F3B40

// 0x000000014004D110
void sub_000000014004D110()
{
    sub_0000000140D906A0(&g_00000001434F3B40);
    atexit(sub_0000000141C8C770);
}
