struct Elem_1411A84E0
{
    char data[0x10];
};

struct Vec_1411A84E0
{
    Elem_1411A84E0* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140A7D770(Elem_1411A84E0* pElem);   // 0x0000000140A7D770

struct Obj_1411A84E0
{
    char unk0x00[0x8];
    Vec_1411A84E0* pVec;                    // 0x08
    int nState;                             // 0x10
    char unk0x14[0x4];
    short nOther;                           // 0x18
};

// Resets the state fields, then releases every element of the list and empties it.
// 0x00000001411A84E0
void sub_00000001411A84E0(Obj_1411A84E0* pObj)
{
    pObj->nOther = 0;
    pObj->nState = 0;
    if (pObj->pVec)
    {
        for (int i = 0; i < pObj->pVec->nCount; ++i)
            sub_0000000140A7D770(&pObj->pVec->pData[i]);
        pObj->pVec->nCount = 0;
    }
}
