int sub_0000000140823E40(void* p); // 0x0000000140823E40

struct Target_140C9A3E0 { char pad[0x10]; unsigned int nFlags; char pad2[0x30 - 0x14]; int nValue; };

struct Functor_140C9A3E0
{
    void* vtbl;
    Target_140C9A3E0** ppTarget;
    void Invoke(void** pArg);
};

// 0x0000000140C9A3E0
void Functor_140C9A3E0::Invoke(void** pArg)
{
    Target_140C9A3E0* pTarget = *ppTarget;
    int nValue = sub_0000000140823E40(*pArg);
    pTarget->nFlags |= 0x20;
    pTarget->nValue = nValue;
}
