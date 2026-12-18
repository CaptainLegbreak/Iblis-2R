// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434CE220, clears
// the pointer at 0x1434CE250 and registers its destructor (0x141C8A950) with atexit.

struct sub_000000014004A8D0_Object;

void sub_0000000140A3F220(sub_000000014004A8D0_Object* pObject);   // 0x0000000140A3F220
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8A950();   // 0x0000000141C8A950
extern sub_000000014004A8D0_Object g_00000001434CE220;   // 0x00000001434CE220
extern void* g_00000001434CE250;   // 0x00000001434CE250

// 0x000000014004B530
void sub_000000014004B530()
{
    sub_0000000140A3F220(&g_00000001434CE220);
    g_00000001434CE250 = nullptr;
    atexit(sub_0000000141C8A950);
}
