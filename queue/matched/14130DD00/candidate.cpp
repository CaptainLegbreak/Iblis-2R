void sub_00000001414F81DC(void* p);   // 0x00000001414F81DC
struct Obj_14130DD00 { char pad[0x80]; void* pData; };

// 0x000000014130DD00
void sub_000000014130DD00(Obj_14130DD00* pThis)
{
    if (pThis->pData)
        sub_00000001414F81DC(pThis->pData);
}
