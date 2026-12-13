struct Elem_1411C7070
{
    char data[0x10];
};

struct Vec_1411C7070
{
    Elem_1411C7070* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140A7D770(Elem_1411C7070* pElem);   // 0x0000000140A7D770

struct Obj_1411C7070
{
    char unk0x00[0x8];
    Vec_1411C7070* pVec;                    // 0x08
    int nState;                             // 0x10
};

void sub_00000001411C6FE0(Obj_1411C7070* pObj);   // 0x00000001411C6FE0

// Runs the base reset, zeroes the state, then releases every element of the list and empties it.
// 0x00000001411C7070
void sub_00000001411C7070(Obj_1411C7070* pObj)
{
    sub_00000001411C6FE0(pObj);
    pObj->nState = 0;
    Vec_1411C7070* pVec = pObj->pVec;
    if (pVec)
    {
        for (int i = pObj->nState; i < pVec->nCount; ++i)
        {
            sub_0000000140A7D770(&pVec->pData[i]);
            pVec = pObj->pVec;
        }
        pVec->nCount = 0;
    }
}
