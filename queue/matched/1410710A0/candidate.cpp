struct Obj_1410710A0 { void* vtbl; void* pTarget; };

void sub_000000014106B9F0(void* pTarget, void* pA, void* pB);   // 0x000000014106B9F0

// 0x00000001410710A0
void sub_00000001410710A0(Obj_1410710A0* pThis)
{
    sub_000000014106B9F0(pThis->pTarget, (char*)pThis + 0x38, (char*)pThis + 0x10);
}
