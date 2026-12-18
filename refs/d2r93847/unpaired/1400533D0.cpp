// Dynamic initializer (stands for the compiler's ??__E symbol): constructs the global object 0x143562480 (base
// constructor 0x14121FD70), sets its vtable 0x141E9A898, clears the flag 0x1435628F8 and registers the destructor
// 0x141C913C0 with atexit.

struct sub_00000001400533D0_Object
{
    const void* pVtable;                             // +0x00
};

extern sub_00000001400533D0_Object g_0000000143562480;   // 0x0000000143562480
extern bool g_00000001435628F8;   // 0x00000001435628F8
extern const void* const g_0000000141E9A898;   // 0x0000000141E9A898
void sub_000000014121FD70(sub_00000001400533D0_Object* pObject);   // 0x000000014121FD70
void sub_0000000141C913C0();   // 0x0000000141C913C0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x00000001400533D0
void sub_00000001400533D0()
{
    sub_000000014121FD70(&g_0000000143562480);
    g_0000000143562480.pVtable = &g_0000000141E9A898;
    g_00000001435628F8 = false;
    atexit(sub_0000000141C913C0);
}
