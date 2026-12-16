// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void Payload_140C2D9A0(void* pTo, const void* pFrom);   // 0x000000014005D060
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FF030[];   // 0x00000001417FF030

// 0x000000014136D9B0
void** sub_000000014136D9B0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    Payload_140C2D9A0(&pWhere[1], &pThis[1]);
    pWhere[0] = g_00000001417FF030;
    return pWhere;
}
