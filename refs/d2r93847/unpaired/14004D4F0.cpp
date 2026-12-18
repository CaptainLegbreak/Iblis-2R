// A global's dynamic initializer, written as a plain function: initialises the object at 0x14353DD40 and
// registers its destructor (0x141C8CC50) with atexit.

struct sub_000000014004D4F0_Object;

void sub_0000000140DF8EC0(sub_000000014004D4F0_Object* pObject);   // 0x0000000140DF8EC0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8CC50();   // 0x0000000141C8CC50
extern sub_000000014004D4F0_Object g_000000014353DD40;   // 0x000000014353DD40

// 0x000000014004D4F0
void sub_000000014004D4F0()
{
    sub_0000000140DF8EC0(&g_000000014353DD40);
    atexit(sub_0000000141C8CC50);
}
