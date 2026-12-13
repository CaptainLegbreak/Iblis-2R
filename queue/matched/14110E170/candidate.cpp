struct Obj_14110E170 { void* vtbl; void* pTarget; };

void sub_0000000141106980(void* pTarget, void* pA, void* pB);   // 0x0000000141106980

// 0x000000014110E170
void sub_000000014110E170(Obj_14110E170* pThis)
{
    sub_0000000141106980(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
