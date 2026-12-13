struct Obj_141125360 { void* vtbl; void* pTarget; };

void sub_0000000141123CC0(void* pTarget, void* pA, void* pB);   // 0x0000000141123CC0

// 0x0000000141125360
void sub_0000000141125360(Obj_141125360* pThis)
{
    sub_0000000141123CC0(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x48);
}
