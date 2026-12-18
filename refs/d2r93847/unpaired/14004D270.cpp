// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434F4FF8 and
// registers its destructor (0x141C8C960) with atexit.

struct sub_000000014004D270_Object;

void sub_0000000140DF9B50(sub_000000014004D270_Object* pObject);   // 0x0000000140DF9B50
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8C960();   // 0x0000000141C8C960
extern sub_000000014004D270_Object g_00000001434F4FF8;   // 0x00000001434F4FF8

// 0x000000014004D270
void sub_000000014004D270()
{
    sub_0000000140DF9B50(&g_00000001434F4FF8);
    atexit(sub_0000000141C8C960);
}
