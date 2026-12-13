struct Obj_14110E050 { void* vtbl; void* pTarget; };

void sub_0000000141106D00(void* pTarget, void* pA, void* pB);   // 0x0000000141106D00

// 0x000000014110E050
void sub_000000014110E050(Obj_14110E050* pThis)
{
    sub_0000000141106D00(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
