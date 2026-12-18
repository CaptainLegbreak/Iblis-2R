// A global's dynamic initializer, written as a plain function: initialises the object at 0x1435460C0 and
// registers its destructor (0x141C8EAF0) with atexit.

struct sub_000000014004F9F0_Object;

void sub_0000000141227270(sub_000000014004F9F0_Object* pObject);   // 0x0000000141227270
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8EAF0();   // 0x0000000141C8EAF0
extern sub_000000014004F9F0_Object g_00000001435460C0;   // 0x00000001435460C0

// 0x000000014004F9F0
void sub_000000014004F9F0()
{
    sub_0000000141227270(&g_00000001435460C0);
    atexit(sub_0000000141C8EAF0);
}
