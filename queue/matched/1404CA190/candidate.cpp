struct Part_1404CA190
{
    float fValue;
    unsigned long long nFirst;
    unsigned long long nSecond;

    Part_1404CA190(const Part_1404CA190& tOther)
        : fValue(tOther.fValue), nFirst(tOther.nFirst), nSecond(tOther.nSecond)
    {
    }
    Part_1404CA190& operator=(const Part_1404CA190&) = default;
};

struct Elem_1404CA190
{
    Part_1404CA190 tFirst;
    Part_1404CA190 tSecond;
    Part_1404CA190 tThird;
    Part_1404CA190 tFourth;
};

struct Owner_1404CA190
{
    char aPad[0x38];
    Elem_1404CA190* pBegin;             // 0x38
    Elem_1404CA190* pEnd;               // 0x40
};

// Moves the last element into slot nIndex and drops the last element.
// 0x00000001404CA190
void sub_00000001404CA190(Owner_1404CA190* pThis, unsigned long long nIndex)
{
    Elem_1404CA190 tLast = pThis->pEnd[-1];
    pThis->pBegin[nIndex] = tLast;
    --pThis->pEnd;
}
