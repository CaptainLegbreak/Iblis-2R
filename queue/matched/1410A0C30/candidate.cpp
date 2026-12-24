struct Obj_1410A0C30 { void* vtbl; void* pTarget; };

void sub_000000014109F590(void* pTarget, void* pA, void* pB);   // 0x000000014109F590

// 0x00000001410A0C30
void sub_00000001410A0C30(Obj_1410A0C30* pThis)
{
    sub_000000014109F590(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x48);
}
