struct Obj_1401C37E0 { char pad[0x124]; unsigned int dwFlags; };

// 0x00000001401C37E0
int sub_00000001401C37E0(Obj_1401C37E0* pThis)
{
    if (pThis)
        pThis->dwFlags |= 0xE;
    return 1;
}
