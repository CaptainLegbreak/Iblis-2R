struct Obj_1414A1DE0 { char pad[0x18]; unsigned int dwFlags; };

// 0x00000001414A1DE0
Obj_1414A1DE0* sub_00000001414A1DE0(Obj_1414A1DE0* pThis)
{
    pThis->dwFlags &= ~0x600u;
    pThis->dwFlags |= 0x800;
    return pThis;
}
