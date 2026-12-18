// A global's dynamic initializer, written as a plain function: initialises the object at 0x143BC4ED0 (with 0)
// and registers its destructor (0x141CAC380) with atexit.

struct sub_00000001400714D0_Object;

void sub_0000000141594D60(sub_00000001400714D0_Object* pObject, int nValue);   // 0x0000000141594D60
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141CAC380();   // 0x0000000141CAC380
extern sub_00000001400714D0_Object g_0000000143BC4ED0;   // 0x0000000143BC4ED0

// 0x00000001400714D0
void sub_00000001400714D0()
{
    sub_0000000141594D60(&g_0000000143BC4ED0, 0);
    atexit(sub_0000000141CAC380);
}
