// Dynamic initializer (stands for the compiler's ??__E symbol): a global container bound to the Fog allocator,
// begin and end cleared, destructor 0x141CA95B0 registered with atexit.

struct DamageAllocator;

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
extern DamageAllocator* g_0000000143B41880;   // 0x0000000143B41880
extern void* g_0000000143B41888;   // 0x0000000143B41888
extern void* g_0000000143B41890;   // 0x0000000143B41890
void sub_0000000141CA95B0();   // 0x0000000141CA95B0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014006E0B0
void sub_000000014006E0B0()
{
    g_0000000143B41880 = FOG_GetAllocator();
    g_0000000143B41888 = nullptr;
    g_0000000143B41890 = nullptr;
    atexit(sub_0000000141CA95B0);
}
