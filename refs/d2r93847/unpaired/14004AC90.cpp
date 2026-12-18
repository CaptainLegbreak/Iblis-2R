// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434CA838 and
// registers its destructor (0x141C8A450) with atexit.

struct sub_000000014004AC90_Object;

void sub_0000000140A3F220(sub_000000014004AC90_Object* pObject);   // 0x0000000140A3F220
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8A450();   // 0x0000000141C8A450
extern sub_000000014004AC90_Object g_00000001434CA838;   // 0x00000001434CA838

// 0x000000014004AC90
void sub_000000014004AC90()
{
    sub_0000000140A3F220(&g_00000001434CA838);
    atexit(sub_0000000141C8A450);
}
