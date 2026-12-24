struct Obj_14107E5B0 { void* vtbl; void* pTarget; };

void sub_000000014107A1A0(void* pTarget, void* pA, void* pB);   // 0x000000014107A1A0

// 0x000000014107E5B0
void sub_000000014107E5B0(Obj_14107E5B0* pThis)
{
    sub_000000014107A1A0(pThis->pTarget, (char*)pThis + 0x18, (char*)pThis + 0x10);
}
