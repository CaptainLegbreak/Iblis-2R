// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void Payload_1402A5F00(void* pTo, void* pFrom);   // 0x00000001402A5050
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_0000000141761718[];   // 0x000000014173C730

// 0x0000000140642FB0
void** sub_0000000140642FB0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    Payload_1402A5F00(&pWhere[1], &pThis[1]);
    pWhere[0] = g_0000000141761718;
    return pWhere;
}
