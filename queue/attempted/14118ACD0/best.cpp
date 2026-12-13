struct Elem_14118ACD0
{
    char data[0x10];
};

struct Vec_14118ACD0
{
    Elem_14118ACD0* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140A7D770(Elem_14118ACD0* pElem);   // 0x0000000140A7D770

struct Obj_14118ACD0
{
    char unk0x00[0x8];
    Vec_14118ACD0* pVec;                    // 0x08
    int nState;                             // 0x10
    char unk0x14[0x4];
    int nOther;                             // 0x18
};

// Resets the state fields, then releases every element of the list and empties it.
// 0x000000014118ACD0
void sub_000000014118ACD0(Obj_14118ACD0* pObj)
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
