struct Elem_1411B1690
{
    char data[0x10];
};

struct Vec_1411B1690
{
    Elem_1411B1690* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140A7D770(Elem_1411B1690* pElem);   // 0x0000000140A7D770

struct Obj_1411B1690
{
    char unk0x00[0x8];
    Vec_1411B1690* pVec;                    // 0x08
    int nState;                             // 0x10
    char aMember[0x8];                      // 0x18
};

void sub_00000001407245B0(char* pMember);   // 0x00000001407245B0

// Resets the state fields, then releases every element of the list and empties it.
// 0x00000001411B1690
void sub_00000001411B1690(Obj_1411B1690* pObj)
{
    sub_00000001407245B0(pObj->aMember);
    pObj->nState = 0;
    if (pObj->pVec)
    {
        for (int i = 0; i < pObj->pVec->nCount; ++i)
            sub_0000000140A7D770(&pObj->pVec->pData[i]);
        pObj->pVec->nCount = 0;
    }
}
