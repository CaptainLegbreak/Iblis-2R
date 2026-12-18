// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434B3E00 and
// registers its destructor (0x141C89180) with atexit.

struct sub_0000000140047A00_Object;

void sub_000000014122C580(sub_0000000140047A00_Object* pObject);   // 0x000000014122C580
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C89180();   // 0x0000000141C89180
extern sub_0000000140047A00_Object g_00000001434B3E00;   // 0x00000001434B3E00

// 0x0000000140047A00
void sub_0000000140047A00()
{
    sub_000000014122C580(&g_00000001434B3E00);
    atexit(sub_0000000141C89180);
}
