struct Obj_141089C90 { void* vtbl; void* pTarget; };

void sub_0000000141082940(void* pTarget, void* pA, void* pB);   // 0x0000000141082940

// 0x0000000141089C90
void sub_0000000141089C90(Obj_141089C90* pThis)
{
    sub_0000000141082940(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
