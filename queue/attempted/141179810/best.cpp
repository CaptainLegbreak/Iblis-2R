struct Elem_141179810
{
    char data[0x10];
};

struct Vec_141179810
{
    Elem_141179810* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140A7D770(Elem_141179810* pElem);   // 0x0000000140A7D770

struct Obj_141179810
{
    char unk0x00[0x8];
    Vec_141179810* pVec;                    // 0x08
    int nState;                             // 0x10
    void* pCurrent;                         // 0x18
    void* pNext;                            // 0x20
};

// Resets the state fields, then releases every element of the list and empties it.
// 0x0000000141179810
void sub_0000000141179810(Obj_141179810* pObj)
{
    pObj->pCurrent = nullptr;
    pObj->pNext = nullptr;
    pObj->nState = 0;
    if (pObj->pVec)
    {
        for (int i = 0; i < pObj->pVec->nCount; ++i)
            sub_0000000140A7D770(&pObj->pVec->pData[i]);
        pObj->pVec->nCount = 0;
    }
}
