// Copy-constructs the object into pOut: the base constructor sets the base vtable (0x141717B20),
// the 32 bytes of data are copied, then the derived constructor installs its own vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* const g_000000014173B398[];   // 0x000000014173B398

struct sub_00000001405FCD30Data { long long a[4]; };
struct sub_00000001405FCD30Obj { const void* const* pVTable; sub_00000001405FCD30Data data; };

// 0x00000001405FCD30
sub_00000001405FCD30Obj* sub_00000001405FCD30(const sub_00000001405FCD30Obj* pThis, sub_00000001405FCD30Obj* pOut)
{
    pOut->pVTable = g_0000000141717B20;
    pOut->data = pThis->data;
    pOut->pVTable = g_000000014173B398;
    return pOut;
}
