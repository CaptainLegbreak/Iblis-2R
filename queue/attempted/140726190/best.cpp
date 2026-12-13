struct Elem_140726190
{
    char data[0x10];
};

struct Vec_140726190
{
    Elem_140726190* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

struct State_140726190
{
    int nState;                             // 0x00
    void* pCurrent;                         // 0x08
    bool bFlag;                             // 0x10

    void Reset()
    {
        pCurrent = nullptr;
        bFlag = false;
        nState = 0;
    }
};

struct Obj_140726190
{
    char unk0x00[0x8];
    Vec_140726190* pVec;                    // 0x08
    State_140726190 tState;                 // 0x10
};

void sub_0000000140A7D770(Elem_140726190* pElem);   // 0x0000000140A7D770

// Resets the object's state, then releases every element of its list and empties it.
// 0x0000000140726190
void sub_0000000140726190(Obj_140726190* pObj)
{
    pObj->tState.Reset();
    Vec_140726190* pVec = pObj->pVec;
    if (pVec)
    {
        for (int i = 0; i < pVec->nCount; ++i)
        {
            sub_0000000140A7D770(&pVec->pData[i]);
            pVec = pObj->pVec;
        }
        pVec->nCount = 0;
    }
}
