void sub_00000001414F81D0(void* p);   // 0x00000001414F81D0
struct Obj_14130DD20 { char pad[0x80]; void* pData; };

// 0x000000014130DD20
void sub_000000014130DD20(Obj_14130DD20* pThis)
{
    if (pThis->pData)
        sub_00000001414F81D0(pThis->pData);
}
