// A global's dynamic initializer, written as a plain function: initialises the object at 0x142A8E718 and
// registers its destructor (0x141C7F160) with atexit.

struct sub_000000014003A400_Object;

void sub_000000014017DA90(sub_000000014003A400_Object* pObject);   // 0x000000014017DA90
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C7F160();   // 0x0000000141C7F160
extern sub_000000014003A400_Object g_0000000142A8E718;   // 0x0000000142A8E718

// 0x000000014003A400
void sub_000000014003A400()
{
    sub_000000014017DA90(&g_0000000142A8E718);
    atexit(sub_0000000141C7F160);
}
