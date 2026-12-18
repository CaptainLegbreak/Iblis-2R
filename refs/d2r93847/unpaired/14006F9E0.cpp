// Dynamic initializer (stands for the compiler's ??__E symbol): the global callable storage 0x1429EEC08 receives a
// stateless callable (its 8-byte slot from 0x141508F50, size 8, alignment 8, holding the vtable 0x141FE0568); its destructor
// 0x141CAB2B0 is registered with atexit.

struct sub_000000014006F9E0_Storage
{
    unsigned long long nTaggedObject;                // +0x00
};

extern sub_000000014006F9E0_Storage g_00000001429EEC08;   // 0x00000001429EEC08
extern const void* const g_0000000141FE0568;   // 0x0000000141FE0568
void* sub_0000000141508F50(sub_000000014006F9E0_Storage* pStorage, unsigned long long nSize, unsigned long long nAlign, bool bFlag);   // 0x0000000141508F50
void sub_0000000141CAB2B0();   // 0x0000000141CAB2B0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014006F9E0
void sub_000000014006F9E0()
{
    *static_cast<const void**>(sub_0000000141508F50(&g_00000001429EEC08, 8, 8, true)) = &g_0000000141FE0568;
    atexit(sub_0000000141CAB2B0);
}
