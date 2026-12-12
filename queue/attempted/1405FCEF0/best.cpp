// Copy-constructs the object into pOut: the base constructor sets the base vtable (0x141717B20),
// the 32 bytes of data are copied, then the derived constructor installs its own vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* const g_000000014173B338[];   // 0x000000014173B338

struct sub_00000001405FCEF0Data { long long a[4]; };
struct sub_00000001405FCEF0Obj { const void* const* pVTable; sub_00000001405FCEF0Data data; };

// 0x00000001405FCEF0
sub_00000001405FCEF0Obj* sub_00000001405FCEF0(const sub_00000001405FCEF0Obj* pThis, sub_00000001405FCEF0Obj* pOut)
{
    pOut->pVTable = g_0000000141717B20;
    pOut->data = pThis->data;
    pOut->pVTable = g_000000014173B338;
    return pOut;
}
