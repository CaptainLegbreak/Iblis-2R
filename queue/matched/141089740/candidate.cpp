struct Obj_141089740 { void* vtbl; void* pTarget; };

void sub_0000000141083A40(void* pTarget, void* pA, void* pB);   // 0x0000000141083A40

// 0x0000000141089740
void sub_0000000141089740(Obj_141089740* pThis)
{
    sub_0000000141083A40(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
