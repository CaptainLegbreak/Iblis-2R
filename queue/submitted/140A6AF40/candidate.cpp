// A computed offset; -1 while the end marker at +0x28 is unset (INT_MAX).

struct sub_0000000140A6AF40_Object
{
    char _unk0x00[0x08];
    int nA;                                          // +0x08
    char _unk0x0C[0x04];
    int nB;                                          // +0x10
    char _unk0x14[0x04];
    int nC;                                          // +0x18
    char _unk0x1C[0x0C];
    int nD;                                          // +0x28
    int nE;                                          // +0x2C
};

// 0x0000000140A6AF40
int sub_0000000140A6AF40(sub_0000000140A6AF40_Object* pObject)
{
    if (pObject->nD == 0x7FFFFFFF)
        return -1;
    return pObject->nE - pObject->nC - pObject->nA + pObject->nB + pObject->nD;
}
