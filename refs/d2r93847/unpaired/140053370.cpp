// A global's dynamic initializer, written as a plain function: initialises the object at 0x143561DD8 and
// registers its destructor (0x141C912A0) with atexit.

struct sub_0000000140053370_Object;

void sub_00000001412AE4C0(sub_0000000140053370_Object* pObject);   // 0x00000001412AE4C0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C912A0();   // 0x0000000141C912A0
extern sub_0000000140053370_Object g_0000000143561DD8;   // 0x0000000143561DD8

// 0x0000000140053370
void sub_0000000140053370()
{
    sub_00000001412AE4C0(&g_0000000143561DD8);
    atexit(sub_0000000141C912A0);
}
