// Ported by tools/clone_port.py from the verified 0x00000001405D3640 (sub_00000001405D3640): the same code once relocations are masked.
// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void Payload_14025E1B0(void* pTo, void* pFrom);   // 0x00000001400F2880
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_000000014164FAF8[];   // 0x000000014164FAF8

// 0x00000001405D3680
void** sub_00000001405D3680(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    Payload_14025E1B0(&pWhere[1], &pThis[1]);
    pWhere[0] = g_000000014164FAF8;
    return pWhere;
}
