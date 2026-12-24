void sub_00000001405FD830(void* pObject);   // 0x00000001405FD830
struct sub_0000000140656320_Part { virtual void A(); virtual void B(); virtual void Refresh(); };
struct sub_0000000140656320_Obj { char pad[0x610]; int nValue; char pad2[0x474]; sub_0000000140656320_Part part; char pad3[0x88]; int nSaved; };

// 0x0000000140656320
void sub_0000000140656320(sub_0000000140656320_Obj* pThis)
{
    sub_00000001405FD830(pThis);
    pThis->nSaved = pThis->nValue;
    pThis->part.Refresh();
}
