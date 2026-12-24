struct Rec_1413ABE80 { bool bFlag; char pad[7]; char data8[8]; };
struct Obj_1413ABE80 { char pad[0x28]; Rec_1413ABE80* pRec; };
void sub_00000001413ABFA0(Obj_1413ABE80* pThis, void* pArg, void* pData, bool bFlag);   // 0x00000001413ABFA0

// 0x00000001413ABE80
void sub_00000001413ABE80(Obj_1413ABE80* pThis, void* pArg)
{
    sub_00000001413ABFA0(pThis, pArg, pThis->pRec->data8, pThis->pRec->bFlag);
}
