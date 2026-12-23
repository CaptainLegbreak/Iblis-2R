// Ported by tools/clone_port.py from the verified 0x0000000140642FB0 (sub_0000000140642FB0): the same code once relocations are masked.
// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void String_000000014005D060(void* pTo, void* pFrom);   // 0x000000014005D060
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FF030[];   // 0x00000001417FF030
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x000000014136D9B0
void** sub_000000014136D9B0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    String_000000014005D060(&pWhere[1], &pThis[1]);
    pWhere[0] = (char*)g_00000001417FF030;
    return pWhere;
}
