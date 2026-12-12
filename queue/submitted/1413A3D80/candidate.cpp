struct Obj_1413A3D80 { void* vtbl; void* pTarget; };

void sub_00000001413A70A0(void* pTarget, void* pA, void* pB);   // 0x00000001413A70A0

// 0x00000001413A3D80
void sub_00000001413A3D80(Obj_1413A3D80* pThis)
{
    sub_00000001413A70A0(pThis->pTarget, (char*)pThis + 0x10, (char*)pThis + 0x38);
}
