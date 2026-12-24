struct Obj_141089DB0 { void* vtbl; void* pTarget; };

void sub_00000001410825C0(void* pTarget, void* pA, void* pB);   // 0x00000001410825C0

// 0x0000000141089DB0
void sub_0000000141089DB0(Obj_141089DB0* pThis)
{
    sub_00000001410825C0(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
