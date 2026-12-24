struct Obj_141088A70 { void* vtbl; void* pTarget; };

void sub_0000000141086D80(void* pTarget, void* pA, void* pB);   // 0x0000000141086D80

// 0x0000000141088A70
void sub_0000000141088A70(Obj_141088A70* pThis)
{
    sub_0000000141086D80(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
