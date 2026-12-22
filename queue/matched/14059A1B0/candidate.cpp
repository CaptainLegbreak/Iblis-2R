struct Element_1406045A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x180];                    // 0x18
    void* p198;                             // 0x198
};
void sub_00000001405A2CE0(Element_1406045A0* pDest, Element_1406045A0* pSource);   // 0x00000001405A2CE0
struct Array_1405A2C50;
void sub_00000001405A2C50(Array_1405A2C50* pArray);   // 0x00000001405A2C50

struct Owner_14059A1B0
{
    char aUnk00[0x38];
    Element_1406045A0* pFirst;              // 0x38
};

// Swaps two entries of the vector of 0x1A0-byte elements (an eight-slot small array and a pointer) through a
// temporary.
// 0x000000014059A1B0
void sub_000000014059A1B0(Owner_14059A1B0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Element_1406045A0* pA = &pThis->pFirst[nFirst];
    Element_1406045A0* pB = &pThis->pFirst[nSecond];
    Element_1406045A0 tTemp;
    tTemp.pData = tTemp.aInline;
    tTemp.nSize = 0;
    tTemp.nCapacity = 0x8000000000000008;
    sub_00000001405A2CE0(&tTemp, pA);
    tTemp.p198 = pA->p198;
    if (pA != pB)
    {
        sub_00000001405A2C50((Array_1405A2C50*)pA);
        sub_00000001405A2CE0(pA, pB);
    }
    pA->p198 = pB->p198;
    if (pB != &tTemp)
    {
        sub_00000001405A2C50((Array_1405A2C50*)pB);
        sub_00000001405A2CE0(pB, &tTemp);
    }
    pB->p198 = tTemp.p198;
    sub_00000001405A2C50((Array_1405A2C50*)&tTemp);
}
