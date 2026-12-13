struct Obj_1410F99F0 { void* vtbl; void* pTarget; };

void sub_00000001410F8BA0(void* pTarget, void* pA, void* pB);   // 0x00000001410F8BA0

// 0x00000001410F99F0
void sub_00000001410F99F0(Obj_1410F99F0* pThis)
{
    sub_00000001410F8BA0(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x30);
}
