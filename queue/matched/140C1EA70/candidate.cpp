// Bound setter: stores the converted value in the target's field at +0x5C and marks that field as set.

struct Source;
int sub_00000001407B2D20(Source* pSource);   // 0x00000001407B2D20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Target
{
    unsigned char pad0[0x10];
    unsigned int nSetMask;
    unsigned char pad14[0x5C - 0x14];
    int nValue;
};

struct Setter
{
    void* pVtbl;
    Target** ppTarget;
    void operator()(Source** ppSource);
};

// 0x0000000140C1EA70
void Setter::operator()(Source** ppSource)
{
    Target* pTarget = *ppTarget;
    pTarget->nValue = sub_00000001407B2D20(*ppSource);
    pTarget->nSetMask |= 0x10000;
}
