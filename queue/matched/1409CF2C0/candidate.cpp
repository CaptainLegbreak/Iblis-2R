// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void Object_00000001409B2E50(void* pTo, const void* pFrom);   // 0x00000001409B2E50
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern char g_0000000141761A40[];   // 0x0000000141761A40

// 0x00000001409CF2C0
void** sub_00000001409CF2C0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717B20;
    Object_00000001409B2E50(&pWhere[1], &pThis[1]);
    pWhere[0] = g_0000000141761A40;
    return pWhere;
}
