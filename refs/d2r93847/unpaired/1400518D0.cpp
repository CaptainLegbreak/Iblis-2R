// A global's dynamic initializer, written as a plain function: initialises the object at 0x1435482A0 and
// registers its destructor (0x141C8FA50) with atexit.

struct sub_00000001400518D0_Object;

void sub_0000000140DF8EC0(sub_00000001400518D0_Object* pObject);   // 0x0000000140DF8EC0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8FA50();   // 0x0000000141C8FA50
extern sub_00000001400518D0_Object g_00000001435482A0;   // 0x00000001435482A0

// 0x00000001400518D0
void sub_00000001400518D0()
{
    sub_0000000140DF8EC0(&g_00000001435482A0);
    atexit(sub_0000000141C8FA50);
}
