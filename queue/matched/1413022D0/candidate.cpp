struct Obj_1413022D0 { char pad[0x21]; bool bDirty; char pad22[2]; int nCount; };
void sub_0000000141301CB0(Obj_1413022D0* pThis, bool bForce);   // 0x0000000141301CB0

// 0x00000001413022D0
void sub_00000001413022D0(Obj_1413022D0* pThis)
{
    pThis->bDirty = true;
    pThis->nCount = 0;
    sub_0000000141301CB0(pThis, true);
}
