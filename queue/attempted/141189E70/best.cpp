struct Elem_141189E70
{
    char data[0x10];
};

struct Vec_141189E70
{
    Elem_141189E70* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140A7D770(Elem_141189E70* pElem);   // 0x0000000140A7D770

struct Obj_141189E70
{
    char unk0x00[0x8];
    Vec_141189E70* pVec;                    // 0x08
    int nState;                             // 0x10
};

void sub_0000000141189DB0(Obj_141189E70* pObj);   // 0x0000000141189DB0

// Runs the base reset, zeroes the state, then releases every element of the list and empties it.
// 0x0000000141189E70
void sub_0000000141189E70(Obj_141189E70* pObj)
{
    sub_0000000141189DB0(pObj);
    pObj->nState = 0;
    if (pObj->pVec)
    {
        for (int i = 0; i < pObj->pVec->nCount; ++i)
            sub_0000000140A7D770(&pObj->pVec->pData[i]);
        pObj->pVec->nCount = 0;
    }
}
