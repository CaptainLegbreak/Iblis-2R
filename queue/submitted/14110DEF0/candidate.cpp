struct Obj_14110DEF0 { void* vtbl; void* pTarget; };

void sub_0000000141107150(void* pTarget, void* pA, void* pB);   // 0x0000000141107150

// 0x000000014110DEF0
void sub_000000014110DEF0(Obj_14110DEF0* pThis)
{
    sub_0000000141107150(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
