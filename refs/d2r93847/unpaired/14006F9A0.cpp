// Dynamic initializer (stands for the compiler's ??__E symbol): the global callable storage 0x1429EEBE0 receives a
// stateless callable (its 8-byte slot from 0x141508F50, size 8, alignment 8, holding the vtable 0x141FE0538); its destructor
// 0x141CAB270 is registered with atexit.

struct sub_000000014006F9A0_Storage
{
    unsigned long long nTaggedObject;                // +0x00
};

extern sub_000000014006F9A0_Storage g_00000001429EEBE0;   // 0x00000001429EEBE0
extern const void* const g_0000000141FE0538;   // 0x0000000141FE0538
void* sub_0000000141508F50(sub_000000014006F9A0_Storage* pStorage, unsigned long long nSize, unsigned long long nAlign, bool bFlag);   // 0x0000000141508F50
void sub_0000000141CAB270();   // 0x0000000141CAB270
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014006F9A0
void sub_000000014006F9A0()
{
    *static_cast<const void**>(sub_0000000141508F50(&g_00000001429EEBE0, 8, 8, true)) = &g_0000000141FE0538;
    atexit(sub_0000000141CAB270);
}
