struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140533E80
{
    char aData[0x138];
};

struct Object_140533E80
{
    Element_140533E80* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x288 - 0x18];
    bool bFlag;                             // 0x288
};

void sub_00000001405487D0(Element_140533E80* pBegin, Element_140533E80* pEnd);   // 0x00000001405487D0
struct Array_140534E70;
Array_140534E70* sub_0000000140533E80(Array_140534E70* pThis, const Array_140534E70* pOther);   // 0x0000000140533E80
struct Array_140534E70;
void sub_0000000140534E70(Array_140534E70* pThis, Array_140534E70* pOther);   // 0x0000000140534E70

struct Owner_140531BB0
{
    char aUnk00[0x38];
    Object_140533E80* pFirst;               // 0x38
};

// Swaps two entries of the vector of 0x290-byte objects (a two-slot small array and a flag) through a temporary.
// 0x0000000140531BB0
void sub_0000000140531BB0(Owner_140531BB0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_140533E80* pA = &pThis->pFirst[nFirst];
    Object_140533E80* pB = &pThis->pFirst[nSecond];
    Object_140533E80 tTemp;
    tTemp.pData = (Element_140533E80*)tTemp.pad18;
    tTemp.nCount = 0;
    tTemp.nHandle = (long long)0x8000000000000002ull;
    sub_0000000140534E70((Array_140534E70*)&tTemp, (Array_140534E70*)pA);
    tTemp.bFlag = pA->bFlag;
    ((Object_140533E80*)sub_0000000140533E80((Array_140534E70*)pA, (const Array_140534E70*)pB));
    if (pB != &tTemp)
    {
        sub_00000001405487D0(pB->pData, pB->pData + pB->nCount);
        if (pB->nHandle >= 0)
        {
            void* pMemory = pB->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pB->pData = 0;
        }
        sub_0000000140534E70((Array_140534E70*)pB, (Array_140534E70*)&tTemp);
    }
    Element_140533E80* pEnd = tTemp.pData + tTemp.nCount;
    Element_140533E80* pBegin = tTemp.pData;
    pB->bFlag = tTemp.bFlag;
    sub_00000001405487D0(pBegin, pEnd);
    if (tTemp.nHandle >= 0)
    {
        void* pMemory = tTemp.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
