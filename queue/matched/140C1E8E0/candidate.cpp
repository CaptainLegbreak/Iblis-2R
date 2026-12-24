int sub_00000001407B2D20(void* p); // 0x00000001407B2D20

struct Target_140C1E8E0 { char pad[0x10]; unsigned int nFlags; char pad2[0x30 - 0x14]; int nValue; };

struct Functor_140C1E8E0
{
    void* vtbl;
    Target_140C1E8E0** ppTarget;
    void Invoke(void** pArg);
};

// 0x0000000140C1E8E0
void Functor_140C1E8E0::Invoke(void** pArg)
{
    Target_140C1E8E0* pTarget = *ppTarget;
    int nValue = sub_00000001407B2D20(*pArg);
    pTarget->nFlags |= 0x20;
    pTarget->nValue = nValue;
}
