void sub_000000014066D170(void* pObject);   // 0x000000014066D170
struct sub_00000001406C5C00_Part { virtual void A(); virtual void B(); virtual void Refresh(); };
struct sub_00000001406C5C00_Obj { char pad[0x610]; int nValue; char pad2[0x474]; sub_00000001406C5C00_Part part; char pad3[0x88]; int nSaved; };

// 0x00000001406C5C00
void sub_00000001406C5C00(sub_00000001406C5C00_Obj* pThis)
{
    sub_000000014066D170(pThis);
    pThis->nSaved = pThis->nValue;
    pThis->part.Refresh();
}
