struct Target_140C32830 { char pad[0x40]; int nMode; };
struct Obj_140C32830 { void* vtbl; Target_140C32830* pTarget; };

// 0x0000000140C32830
void sub_0000000140C32830(Obj_140C32830* pThis, bool* pFlag)
{
    pThis->pTarget->nMode = !*pFlag ? 4 : 1;
}
