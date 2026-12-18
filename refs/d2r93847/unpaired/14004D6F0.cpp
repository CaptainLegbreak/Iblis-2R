// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434FF390 and
// registers its destructor (0x141C8CED0) with atexit.

struct sub_000000014004D6F0_Object;

void sub_0000000140DF8EC0(sub_000000014004D6F0_Object* pObject);   // 0x0000000140DF8EC0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8CED0();   // 0x0000000141C8CED0
extern sub_000000014004D6F0_Object g_00000001434FF390;   // 0x00000001434FF390

// 0x000000014004D6F0
void sub_000000014004D6F0()
{
    sub_0000000140DF8EC0(&g_00000001434FF390);
    atexit(sub_0000000141C8CED0);
}
