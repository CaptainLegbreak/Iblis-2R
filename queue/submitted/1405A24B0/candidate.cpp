struct Head_1405A24B0
{
    unsigned long long aValues[4];          // 0x00
};

struct Inner_1405A24B0
{
    unsigned char aData[0x98];
};

void sub_00000001404D4A20(Inner_1405A24B0* pDst, const Inner_1405A24B0* pSrc);   // 0x00000001404D4A20
// iblis: differs here the member it copies is a 0x98-byte block at 0x28

struct Object_1405A24B0
{
    Head_1405A24B0 tHead;                          // 0x00
    void* p20;                              // 0x20
    Inner_1405A24B0 tInner;                        // 0x28
    int nC0;                                // 0xC0
    int nC4;                                // 0xC4
    int nC8;                                // 0xC8
    int nCC;                                // 0xCC
    unsigned char bD0;                      // 0xD0
};

// Copies the object: the plain head, the inner block through its copy, then the four ints and the flag.
// 0x00000001405A24B0
Object_1405A24B0* sub_00000001405A24B0(Object_1405A24B0* pThis, const Object_1405A24B0* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->p20 = pOther->p20;
    sub_00000001404D4A20(&pThis->tInner, &pOther->tInner);
    pThis->nC0 = pOther->nC0;
    pThis->nC4 = pOther->nC4;
    pThis->nC8 = pOther->nC8;
    pThis->nCC = pOther->nCC;
    pThis->bD0 = pOther->bD0;
    return pThis;
}
