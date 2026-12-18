// 0x000000014004B310  dynamic initializer of the global object at 0x1434CDD50
// Written as a plain function (it stands for the compiler's ??__E symbol): the base constructor 0x140AA3DF0 gets
// the object and the buffer object at 0x1434CDD90, the derived vtable 0x141DA7000 is stored, the buffer object is
// initialised (0x140AA3BE0, as in the verified 0x140AA5670) and the destructor 0x141C8A810 goes to atexit.

struct sub_000000014004B310_Object
{
    const void* pVTable;                             // +0x00
};

struct sub_000000014004B310_Buffer
{
    int nValue;                                      // +0x00

    void Init(int nArg);   // 0x0000000140AA3BE0
};

void sub_0000000140AA3DF0(sub_000000014004B310_Object* pObject, int nArg2, int nArg3, sub_000000014004B310_Buffer* pBuffer, int nCount, void* pArg6);   // 0x0000000140AA3DF0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8A810();   // 0x0000000141C8A810
extern sub_000000014004B310_Object g_00000001434CDD50;   // 0x00000001434CDD50
extern sub_000000014004B310_Buffer g_00000001434CDD90;   // 0x00000001434CDD90
extern const void* const g_0000000141DA7000[];   // 0x0000000141DA7000

// 0x000000014004B310
void sub_000000014004B310()
{
    sub_0000000140AA3DF0(&g_00000001434CDD50, 0, 0, &g_00000001434CDD90, 0x14, nullptr);
    g_00000001434CDD50.pVTable = g_0000000141DA7000;
    g_00000001434CDD90.Init(0);
    atexit(sub_0000000141C8A810);
}
