struct Obj_14110DB00 { void* vtbl; void* pTarget; };

void sub_0000000141107E00(void* pTarget, void* pA, void* pB);   // 0x0000000141107E00

// 0x000000014110DB00
void sub_000000014110DB00(Obj_14110DB00* pThis)
{
    sub_0000000141107E00(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
