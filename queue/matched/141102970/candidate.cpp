struct Obj_141102970 { void* vtbl; void* pTarget; };

void sub_00000001410FE640(void* pTarget, void* pA, void* pB);   // 0x00000001410FE640

// 0x0000000141102970
void sub_0000000141102970(Obj_141102970* pThis)
{
    sub_00000001410FE640(pThis->pTarget, (char*)pThis + 0x18, (char*)pThis + 0x10);
}
