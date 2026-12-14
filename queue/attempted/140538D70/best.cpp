// Removes element nIndex by moving the last element into its place and dropping the last element.
struct alignas(16) Payload_140538D70
{
    long long a[2];
};

struct Optional_140538D70
{
    union
    {
        char cEmpty;
        Payload_140538D70 tValue;
    };
    bool bHasValue;

    Optional_140538D70(const Optional_140538D70& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            tValue = tOther.tValue;
    }
    ~Optional_140538D70()
    {
        bHasValue = false;
    }
};

struct Element_140538D70
{
    float f00;                    // 0x00
    float a04[2];                 // 0x04
    int n0C;                      // 0x0C
    Optional_140538D70 tOpt;      // 0x10
};

void sub_0000000140539AE0(Element_140538D70* pDst, Element_140538D70* pSrc);   // 0x0000000140539AE0

struct Owner_140538D70
{
    char unk0x00[0x38];
    Element_140538D70* pBegin;    // 0x38
    Element_140538D70* pEnd;      // 0x40
};

// 0x0000000140538D70
void sub_0000000140538D70(Owner_140538D70* pThis, unsigned long long nIndex)
{
    Element_140538D70 tLast(pThis->pEnd[-1]);
    sub_0000000140539AE0(&pThis->pBegin[nIndex], &tLast);
    pThis->pEnd[-1].~Element_140538D70();
    --pThis->pEnd;
}
