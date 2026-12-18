// Dynamic initializer (stands for the compiler's ??__E symbol): a global container bound to the Fog allocator, its
// begin, end and count cleared, destructor 0x141C7E360 registered with atexit.

struct DamageAllocator;

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
extern DamageAllocator* g_0000000142A889A0;   // 0x0000000142A889A0
extern void* g_0000000142A889A8;   // 0x0000000142A889A8
extern void* g_0000000142A889B0;   // 0x0000000142A889B0
extern int g_0000000142A889B8;   // 0x0000000142A889B8
void sub_0000000141C7E360();   // 0x0000000141C7E360
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x00000001400379A0
void sub_00000001400379A0()
{
    g_0000000142A889A0 = FOG_GetAllocator();
    g_0000000142A889A8 = nullptr;
    g_0000000142A889B0 = nullptr;
    g_0000000142A889B8 = 0;
    atexit(sub_0000000141C7E360);
}
