// A global's dynamic initializer, written as a plain function: constructs the object at 0x1432F09C0 with its
// name and registers its destructor (0x141C83CF0) with atexit.

struct sub_0000000140040210_Object;

void sub_0000000141293D40(sub_0000000140040210_Object* pObject, const char* szName);   // 0x0000000141293D40
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C83CF0();   // 0x0000000141C83CF0
extern sub_0000000140040210_Object g_00000001432F09C0;   // 0x00000001432F09C0

// 0x0000000140040210
void sub_0000000140040210()
{
    sub_0000000141293D40(&g_00000001432F09C0, "Combat Log");
    atexit(sub_0000000141C83CF0);
}
