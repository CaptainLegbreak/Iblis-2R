// A global's dynamic initializer, written as a plain function: initialises the object at 0x143546740 and
// registers its destructor (0x141C8EC80) with atexit.

struct sub_000000014004FCC0_Object;

void sub_0000000140DF8EC0(sub_000000014004FCC0_Object* pObject);   // 0x0000000140DF8EC0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8EC80();   // 0x0000000141C8EC80
extern sub_000000014004FCC0_Object g_0000000143546740;   // 0x0000000143546740

// 0x000000014004FCC0
void sub_000000014004FCC0()
{
    sub_0000000140DF8EC0(&g_0000000143546740);
    atexit(sub_0000000141C8EC80);
}
