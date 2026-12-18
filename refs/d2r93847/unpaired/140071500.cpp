// A global's dynamic initializer, written as a plain function: initialises the object at 0x143BC4E70 and
// registers its destructor (0x141CAC3D0) with atexit.

struct sub_0000000140071500_Object;

void sub_0000000141588E90(sub_0000000140071500_Object* pObject);   // 0x0000000141588E90
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141CAC3D0();   // 0x0000000141CAC3D0
extern sub_0000000140071500_Object g_0000000143BC4E70;   // 0x0000000143BC4E70

// 0x0000000140071500
void sub_0000000140071500()
{
    sub_0000000141588E90(&g_0000000143BC4E70);
    atexit(sub_0000000141CAC3D0);
}
