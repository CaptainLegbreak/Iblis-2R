struct Elem_1411CD4D0
{
    char data[0x10];
};

struct Vec_1411CD4D0
{
    Elem_1411CD4D0* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140A7D770(Elem_1411CD4D0* pElem);   // 0x0000000140A7D770

struct Obj_1411CD4D0
{
    char unk0x00[0x8];
    Vec_1411CD4D0* pVec;                    // 0x08
    int nState;                             // 0x10
    void* pCurrent;                         // 0x18
    void* pNext;                            // 0x20
    int nOther;                             // 0x28
};

// Resets the state fields, then releases every element of the list and empties it.
// 0x00000001411CD4D0
void sub_00000001411CD4D0(Obj_1411CD4D0* pObj)
{
    pObj->pCurrent = nullptr;
    pObj->pNext = nullptr;
    pObj->nOther = 0;
    pObj->nState = 0;
    if (pObj->pVec)
    {
        for (int i = 0; i < pObj->pVec->nCount; ++i)
            sub_0000000140A7D770(&pObj->pVec->pData[i]);
        pObj->pVec->nCount = 0;
    }
}
