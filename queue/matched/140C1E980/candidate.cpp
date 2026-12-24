int sub_00000001407B2D20(void* p); // 0x00000001407B2D20

struct Target_140C1E980 { char pad[0x10]; unsigned int nFlags; char pad2[0x34 - 0x14]; int nValue; };

struct Functor_140C1E980
{
    void* vtbl;
    Target_140C1E980** ppTarget;
    void Invoke(void** pArg);
};

// 0x0000000140C1E980
void Functor_140C1E980::Invoke(void** pArg)
{
    Target_140C1E980* pTarget = *ppTarget;
    int nValue = sub_00000001407B2D20(*pArg);
    pTarget->nFlags |= 0x40;
    pTarget->nValue = nValue;
}
