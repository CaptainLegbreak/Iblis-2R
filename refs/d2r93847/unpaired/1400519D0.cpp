// A global's dynamic initializer, written as a plain function: initialises the object at 0x143557020 and
// registers its destructor (0x141C8FBC0) with atexit.

struct sub_00000001400519D0_Object;

void sub_0000000140DF8EC0(sub_00000001400519D0_Object* pObject);   // 0x0000000140DF8EC0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8FBC0();   // 0x0000000141C8FBC0
extern sub_00000001400519D0_Object g_0000000143557020;   // 0x0000000143557020

// 0x00000001400519D0
void sub_00000001400519D0()
{
    sub_0000000140DF8EC0(&g_0000000143557020);
    atexit(sub_0000000141C8FBC0);
}
