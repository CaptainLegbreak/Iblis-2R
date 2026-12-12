struct Obj_14110CE30 { void* vtbl; void* pTarget; };

void sub_000000014110B140(void* pTarget, void* pA, void* pB);   // 0x000000014110B140

// 0x000000014110CE30
void sub_000000014110CE30(Obj_14110CE30* pThis)
{
    sub_000000014110B140(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
