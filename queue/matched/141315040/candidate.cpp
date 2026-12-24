struct Obj_141315040 { void* vtbl; void* pTarget; };

void sub_0000000141318360(void* pTarget, void* pA, void* pB);   // 0x0000000141318360

// 0x0000000141315040
void sub_0000000141315040(Obj_141315040* pThis)
{
    sub_0000000141318360(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
