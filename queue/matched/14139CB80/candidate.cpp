void sub_00000001415868F0(void* p);   // 0x00000001415868F0
struct Obj_14139CB80 { char pad[0x80]; void* pData; };

// 0x000000014139CB80
void sub_000000014139CB80(Obj_14139CB80* pThis)
{
    if (pThis->pData)
        sub_00000001415868F0(pThis->pData);
}
