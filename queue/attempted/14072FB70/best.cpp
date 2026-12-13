struct Elem_14072FB70
{
    char data[0x10];
};

struct Vec_14072FB70
{
    Elem_14072FB70* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

struct State_14072FB70
{
    int nState;                             // 0x00
    void* pCurrent;                         // 0x08
    void* pNext;                            // 0x10
    bool bFlag;                             // 0x18

    void Reset()
    {
        pCurrent = nullptr;
        pNext = nullptr;
        bFlag = false;
        nState = 0;
    }
};

struct Obj_14072FB70
{
    char unk0x00[0x8];
    Vec_14072FB70* pVec;                    // 0x08
    State_14072FB70 tState;                 // 0x10
};

void sub_0000000140A7D770(Elem_14072FB70* pElem);   // 0x0000000140A7D770

// Resets the object's state, then releases every element of its list and empties it.
// 0x000000014072FB70
void sub_000000014072FB70(Obj_14072FB70* pObj)
{
    pObj->tState.Reset();
    Vec_14072FB70* pVec = pObj->pVec;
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
