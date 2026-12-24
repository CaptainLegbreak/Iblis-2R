struct Obj_1412F1440 { char pad[0xE0]; unsigned int dwFlags; char pad2[0x110 - 0xE4]; unsigned int nValue; };

// 0x00000001412F1440
void sub_00000001412F1440(Obj_1412F1440* pThis, unsigned short nValue)
{
    pThis->dwFlags |= 4;
    pThis->nValue = nValue;
}
