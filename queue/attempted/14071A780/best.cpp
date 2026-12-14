extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Elem_14071A780
{
    char data[0x10];
};

struct Vec_14071A780
{
    Elem_14071A780* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

struct State_14071A780
{
    int nState;                             // 0x00
    void* pCurrent;                         // 0x08

    void Reset()
    {
        pCurrent = nullptr;
        memset(&nState, 0, sizeof(nState));
    }
};

struct Obj_14071A780
{
    char unk0x00[0x8];
    Vec_14071A780* pVec;                    // 0x08
    State_14071A780 tState;                 // 0x10
};

void sub_0000000140A7D770(Elem_14071A780* pElem);   // 0x0000000140A7D770

// Resets the object's state, then releases every element of its list and empties it.
// 0x000000014071A780
void sub_000000014071A780(Obj_14071A780* pObj)
{
    pObj->tState.Reset();
    Vec_14071A780* pVec = pObj->pVec;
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
