struct Rec_14143ACB0 { bool bFlag; char pad[7]; char data8[8]; };
struct Obj_14143ACB0 { char pad[0x28]; Rec_14143ACB0* pRec; };
void sub_000000014143ADD0(Obj_14143ACB0* pThis, void* pArg, void* pData, bool bFlag);   // 0x000000014143ADD0

// 0x000000014143ACB0
void sub_000000014143ACB0(Obj_14143ACB0* pThis, void* pArg)
{
    sub_000000014143ADD0(pThis, pArg, pThis->pRec->data8, pThis->pRec->bFlag);
}
