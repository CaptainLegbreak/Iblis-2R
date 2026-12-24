// A computed offset; -1 while the end marker at +0x28 is unset (INT_MAX).

struct sub_00000001409F1230_Object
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

// 0x00000001409F1230
int sub_00000001409F1230(sub_00000001409F1230_Object* pObject)
{
    if (pObject->nD == 0x7FFFFFFF)
        return -1;
    return pObject->nE - pObject->nC - pObject->nA + pObject->nB + pObject->nD;
}
