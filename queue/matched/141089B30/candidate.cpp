struct Obj_141089B30 { void* vtbl; void* pTarget; };

void sub_0000000141082D90(void* pTarget, void* pA, void* pB);   // 0x0000000141082D90

// 0x0000000141089B30
void sub_0000000141089B30(Obj_141089B30* pThis)
{
    sub_0000000141082D90(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
