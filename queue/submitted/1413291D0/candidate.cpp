// Picks one of two ints of the owner at +8 by a flag and passes it with the second argument.
struct Owner1413291D0
{
    char unk0x000[0x178];
    int nValue178;   // +0x178
    int nValue17C;   // +0x17C
};

struct Obj1413291D0
{
    void* pUnk0;              // +0x00
    Owner1413291D0* pOwner;   // +0x08
};

void sub_0000000141128F40(void* pTarget, int nValue);   // 0x0000000141128F40

// 0x00000001413291D0
void sub_00000001413291D0(Obj1413291D0* pThis, void* pTarget, void* pUnused, const bool* pFlag)
{
    int nValue = pThis->pOwner->nValue17C;
    if (*pFlag)
        nValue = pThis->pOwner->nValue178;
    sub_0000000141128F40(pTarget, nValue);
}
