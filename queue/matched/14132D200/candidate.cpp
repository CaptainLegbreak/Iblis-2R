struct Obj_14132D200 { void* vtbl; void* pData; int nSize; };
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// 0x000000014132D200
void sub_000000014132D200(const Obj_14132D200* pThis, void* pTarget)
{
    sub_00000001409F1B30(pTarget, pThis->pData, pThis->nSize);
}
