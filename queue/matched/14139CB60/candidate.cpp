void sub_00000001415868FC(void* p);   // 0x00000001415868FC
struct Obj_14139CB60 { char pad[0x80]; void* pData; };

// 0x000000014139CB60
void sub_000000014139CB60(Obj_14139CB60* pThis)
{
    if (pThis->pData)
        sub_00000001415868FC(pThis->pData);
}
