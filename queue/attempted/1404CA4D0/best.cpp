// Removes element nIndex by moving the last element into its place and dropping the last element.
struct alignas(16) Payload_1404CA4D0
{
    long long a[2];
};

struct Optional_1404CA4D0
{
    union
    {
        char cEmpty;
        Payload_1404CA4D0 tValue;
    };
    bool bHasValue;

    Optional_1404CA4D0(const Optional_1404CA4D0& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            tValue = tOther.tValue;
    }
    ~Optional_1404CA4D0()
    {
        bHasValue = false;
    }
};

struct Element_1404CA4D0
{
    float f00;                    // 0x00
    float a04[2];                 // 0x04
    int n0C;                      // 0x0C
    Optional_1404CA4D0 tOpt;      // 0x10
};

void sub_00000001404CB240(Element_1404CA4D0* pDst, Element_1404CA4D0* pSrc);   // 0x00000001404CB240

struct Owner_1404CA4D0
{
    char unk0x00[0x38];
    Element_1404CA4D0* pBegin;    // 0x38
    Element_1404CA4D0* pEnd;      // 0x40
};

// 0x00000001404CA4D0
void sub_00000001404CA4D0(Owner_1404CA4D0* pThis, unsigned long long nIndex)
{
    Element_1404CA4D0 tLast(pThis->pEnd[-1]);
    sub_00000001404CB240(&pThis->pBegin[nIndex], &tLast);
    pThis->pEnd[-1].~Element_1404CA4D0();
    --pThis->pEnd;
}
