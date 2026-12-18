// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434CF108 and
// registers its destructor (0x141C8AE60) with atexit.

struct sub_000000014004BAA0_Object;

void sub_0000000140A3F220(sub_000000014004BAA0_Object* pObject);   // 0x0000000140A3F220
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8AE60();   // 0x0000000141C8AE60
extern sub_000000014004BAA0_Object g_00000001434CF108;   // 0x00000001434CF108

// 0x000000014004BAA0
void sub_000000014004BAA0()
{
    sub_0000000140A3F220(&g_00000001434CF108);
    atexit(sub_0000000141C8AE60);
}
