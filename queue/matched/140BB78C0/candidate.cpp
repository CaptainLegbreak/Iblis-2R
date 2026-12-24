struct Target_140BB78C0 { char pad[0x40]; int nMode; };
struct Obj_140BB78C0 { void* vtbl; Target_140BB78C0* pTarget; };

// 0x0000000140BB78C0
void sub_0000000140BB78C0(Obj_140BB78C0* pThis, bool* pFlag)
{
    pThis->pTarget->nMode = !*pFlag ? 4 : 1;
}
