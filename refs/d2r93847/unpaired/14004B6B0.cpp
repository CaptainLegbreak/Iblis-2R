// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434CE548 and
// registers its destructor (0x141C8ABC0) with atexit.

struct sub_000000014004B6B0_Object;

void sub_0000000140A3F220(sub_000000014004B6B0_Object* pObject);   // 0x0000000140A3F220
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8ABC0();   // 0x0000000141C8ABC0
extern sub_000000014004B6B0_Object g_00000001434CE548;   // 0x00000001434CE548

// 0x000000014004B6B0
void sub_000000014004B6B0()
{
    sub_0000000140A3F220(&g_00000001434CE548);
    atexit(sub_0000000141C8ABC0);
}
