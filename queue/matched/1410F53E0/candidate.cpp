struct Obj_1410F53E0 { void* vtbl; void* pTarget; };

void sub_00000001410EFCD0(void* pTarget, void* pA, void* pB);   // 0x00000001410EFCD0

// 0x00000001410F53E0
void sub_00000001410F53E0(Obj_1410F53E0* pThis)
{
    sub_00000001410EFCD0(pThis->pTarget, (char*)pThis + 0x38, (char*)pThis + 0x10);
}
