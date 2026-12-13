struct Obj_1413BB590 { void* vtbl; void* pData; int nSize; };
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// 0x00000001413BB590
void sub_00000001413BB590(const Obj_1413BB590* pThis, void* pTarget)
{
    sub_0000000140A6B840(pTarget, pThis->pData, pThis->nSize);
}
