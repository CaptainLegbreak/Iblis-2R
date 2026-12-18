// A global's dynamic initializer, written as a plain function: initialises the object at 0x143548520 and
// registers its destructor (0x141C8FAB0) with atexit.

struct sub_0000000140051900_Object;

void sub_0000000140DF8EC0(sub_0000000140051900_Object* pObject);   // 0x0000000140DF8EC0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8FAB0();   // 0x0000000141C8FAB0
extern sub_0000000140051900_Object g_0000000143548520;   // 0x0000000143548520

// 0x0000000140051900
void sub_0000000140051900()
{
    sub_0000000140DF8EC0(&g_0000000143548520);
    atexit(sub_0000000141C8FAB0);
}
