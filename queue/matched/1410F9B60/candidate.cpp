struct Obj_1410F9B60 { void* vtbl; void* pTarget; };

void sub_00000001410F8900(void* pTarget, void* pA, void* pB);   // 0x00000001410F8900

// 0x00000001410F9B60
void sub_00000001410F9B60(Obj_1410F9B60* pThis)
{
    sub_00000001410F8900(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x30);
}
