// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434EFAB0 and
// registers its destructor (0x141C8AF10) with atexit.

struct sub_000000014004BEF0_Object;

void sub_0000000140A3F220(sub_000000014004BEF0_Object* pObject);   // 0x0000000140A3F220
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8AF10();   // 0x0000000141C8AF10
extern sub_000000014004BEF0_Object g_00000001434EFAB0;   // 0x00000001434EFAB0

// 0x000000014004BEF0
void sub_000000014004BEF0()
{
    sub_0000000140A3F220(&g_00000001434EFAB0);
    atexit(sub_0000000141C8AF10);
}
