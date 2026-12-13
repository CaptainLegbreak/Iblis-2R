struct Obj_14137FC90 { char pad[0xE0]; unsigned int dwFlags; char pad2[0x110 - 0xE4]; unsigned int nValue; };

// 0x000000014137FC90
void sub_000000014137FC90(Obj_14137FC90* pThis, unsigned short nValue)
{
    pThis->dwFlags |= 4;
    pThis->nValue = nValue;
}
