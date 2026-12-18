// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434C4038 and
// registers its destructor (0x141C89920) with atexit.

struct sub_000000014004A300_Object;

void sub_00000001412346A0(sub_000000014004A300_Object* pObject, int nValue);   // 0x00000001412346A0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C89920();   // 0x0000000141C89920
extern sub_000000014004A300_Object g_00000001434C4038;   // 0x00000001434C4038

// 0x000000014004A300
void sub_000000014004A300()
{
    sub_00000001412346A0(&g_00000001434C4038, 1);
    atexit(sub_0000000141C89920);
}
