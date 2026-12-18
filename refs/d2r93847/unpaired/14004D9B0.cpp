// A global's dynamic initializer, written as a plain function: initialises the object at 0x14353DFF8 and
// registers its destructor (0x141C8D240) with atexit.

struct sub_000000014004D9B0_Object;

void sub_000000014122C580(sub_000000014004D9B0_Object* pObject);   // 0x000000014122C580
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8D240();   // 0x0000000141C8D240
extern sub_000000014004D9B0_Object g_000000014353DFF8;   // 0x000000014353DFF8

// 0x000000014004D9B0
void sub_000000014004D9B0()
{
    sub_000000014122C580(&g_000000014353DFF8);
    atexit(sub_0000000141C8D240);
}
