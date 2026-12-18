// A global's dynamic initializer, written as a plain function: initialises the object at 0x143546200 and
// registers its destructor (0x141C8EC90) with atexit.

struct sub_000000014004FCE0_Object;

void sub_0000000140DF8EC0(sub_000000014004FCE0_Object* pObject);   // 0x0000000140DF8EC0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8EC90();   // 0x0000000141C8EC90
extern sub_000000014004FCE0_Object g_0000000143546200;   // 0x0000000143546200

// 0x000000014004FCE0
void sub_000000014004FCE0()
{
    sub_0000000140DF8EC0(&g_0000000143546200);
    atexit(sub_0000000141C8EC90);
}
