struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1405A27B0
{
    char aData[0x138];
};

struct Object_1405A27B0
{
    Element_1405A27B0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x288 - 0x18];
    bool bFlag;                             // 0x288
};

void sub_00000001405B72A0(Element_1405A27B0* pBegin, Element_1405A27B0* pEnd);   // 0x00000001405B72A0
struct Array_1405A37A0;
Array_1405A37A0* sub_00000001405A27B0(Array_1405A37A0* pThis, const Array_1405A37A0* pOther);   // 0x00000001405A27B0
struct Array_1405A37A0;
void sub_00000001405A37A0(Array_1405A37A0* pThis, Array_1405A37A0* pOther);   // 0x00000001405A37A0

struct Owner_1405A04E0
{
    char aUnk00[0x38];
    Object_1405A27B0* pFirst;               // 0x38
};

// Swaps two entries of the vector of 0x290-byte objects (a two-slot small array and a flag) through a temporary.
// 0x00000001405A04E0
void sub_00000001405A04E0(Owner_1405A04E0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_1405A27B0* pA = &pThis->pFirst[nFirst];
    Object_1405A27B0* pB = &pThis->pFirst[nSecond];
    Object_1405A27B0 tTemp;
    tTemp.pData = (Element_1405A27B0*)tTemp.pad18;
    tTemp.nCount = 0;
    tTemp.nHandle = (long long)0x8000000000000002ull;
    sub_00000001405A37A0((Array_1405A37A0*)&tTemp, (Array_1405A37A0*)pA);
    tTemp.bFlag = pA->bFlag;
    ((Object_1405A27B0*)sub_00000001405A27B0((Array_1405A37A0*)pA, (const Array_1405A37A0*)pB));
    if (pB != &tTemp)
    {
        sub_00000001405B72A0(pB->pData, pB->pData + pB->nCount);
        if (pB->nHandle >= 0)
        {
            void* pMemory = pB->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pB->pData = 0;
        }
        sub_00000001405A37A0((Array_1405A37A0*)pB, (Array_1405A37A0*)&tTemp);
    }
    Element_1405A27B0* pEnd = tTemp.pData + tTemp.nCount;
    Element_1405A27B0* pBegin = tTemp.pData;
    pB->bFlag = tTemp.bFlag;
    sub_00000001405B72A0(pBegin, pEnd);
    if (tTemp.nHandle >= 0)
    {
        void* pMemory = tTemp.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
