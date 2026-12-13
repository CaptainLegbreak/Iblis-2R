struct Obj_141530420 { char pad[0x18]; unsigned int dwFlags; };

// 0x0000000141530420
Obj_141530420* sub_0000000141530420(Obj_141530420* pThis)
{
    pThis->dwFlags &= ~0x600u;
    pThis->dwFlags |= 0x800;
    return pThis;
}
