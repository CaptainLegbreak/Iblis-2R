// A global's dynamic initializer, written as a plain function: initialises the object at 0x143BFA418 and
// registers its destructor (0x141CAE980) with atexit.

struct sub_0000000140073F10_Object;

void sub_0000000141A7F430(sub_0000000140073F10_Object* pObject);   // 0x0000000141A7F430
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141CAE980();   // 0x0000000141CAE980
extern sub_0000000140073F10_Object g_0000000143BFA418;   // 0x0000000143BFA418

// 0x0000000140073F10
void sub_0000000140073F10()
{
    sub_0000000141A7F430(&g_0000000143BFA418);
    atexit(sub_0000000141CAE980);
}
