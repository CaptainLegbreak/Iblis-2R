struct Elem_14117C050
{
    char data[0x10];
};

struct Vec_14117C050
{
    Elem_14117C050* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140A7D770(Elem_14117C050* pElem);   // 0x0000000140A7D770

struct Obj_14117C050
{
    char unk0x00[0x8];
    Vec_14117C050* pVec;                    // 0x08
    int nState;                             // 0x10
    char unk0x14[0xC];
    int nOther;                             // 0x20
};

// Resets the state fields, then releases every element of the list and empties it.
// 0x000000014117C050
void sub_000000014117C050(Obj_14117C050* pObj)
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
