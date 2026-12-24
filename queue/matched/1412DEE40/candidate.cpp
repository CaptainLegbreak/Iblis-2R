// Ported by tools/clone_port.py from the verified 0x00000001405D3640 (sub_00000001405D3640): the same code once relocations are masked.
// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void String_000000014005D040(void* pTo, void* pFrom);   // 0x000000014005D040
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141711C50[];   // 0x0000000141711C50

// 0x00000001412DEE40
void** sub_00000001412DEE40(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    String_000000014005D040(&pWhere[1], &pThis[1]);
    pWhere[0] = (char*)g_0000000141711C50;
    return pWhere;
}
