struct Part_140538A30
{
    float fValue;
    unsigned long long nFirst;
    unsigned long long nSecond;

    Part_140538A30(const Part_140538A30& tOther)
        : fValue(tOther.fValue), nFirst(tOther.nFirst), nSecond(tOther.nSecond)
    {
    }
    Part_140538A30& operator=(const Part_140538A30&) = default;
};

struct Elem_140538A30
{
    Part_140538A30 tFirst;
    Part_140538A30 tSecond;
    Part_140538A30 tThird;
    Part_140538A30 tFourth;
};

struct Owner_140538A30
{
    char aPad[0x38];
    Elem_140538A30* pBegin;             // 0x38
    Elem_140538A30* pEnd;               // 0x40
};

// Moves the last element into slot nIndex and drops the last element.
// 0x0000000140538A30
void sub_0000000140538A30(Owner_140538A30* pThis, unsigned long long nIndex)
{
    Elem_140538A30 tLast = pThis->pEnd[-1];
    pThis->pBegin[nIndex] = tLast;
    --pThis->pEnd;
}
