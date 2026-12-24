struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_14047DF50;
void sub_000000014047DF50(Array_14047DF50* pArray);   // 0x000000014047DF50
struct Array_140534970;
Array_140534970* sub_0000000140534260(Array_140534970* pThis, Array_140534970* pOther);   // 0x0000000140534260

struct Record_140548680
{
    char a[0xC0];
};
void sub_0000000140548680(Record_140548680* pBegin, Record_140548680* pEnd);   // 0x0000000140548680

struct Entry_1405340C0
{
    void* aObject[0x24];                // 0x00, an Array_140534970
    bool bFlag;                         // 0x120
};

// Records of 0xC0 bytes; the capacity's top bit marks storage it does not own.
struct Array_1405346D0
{
    Record_140548680* pData;            // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};

struct Array_140534850
{
    void* pFirst;                       // 0x000
    void* pLast;                        // 0x008
    void* pCapacity;                    // 0x010
    Entry_1405340C0 aEntries[3];        // 0x018
    Array_1405346D0 tArray;        // 0x390
};

void sub_0000000140534850(Array_140534850* pThis, Array_140534850* pOther);   // 0x0000000140534850
void sub_00000001405346D0(Array_1405346D0* pThis, Array_1405346D0* pOther);   // 0x00000001405346D0

// Move assignment, the counterpart of the move constructor 0x140533F00: the vector, the three entries with their
// flags, then the small array (its records destroyed and its storage freed first).
// 0x00000001405340C0
Array_140534850* sub_00000001405340C0(Array_140534850* pThis, Array_140534850* pOther)
{
    if (pThis != pOther)
    {
        sub_000000014047DF50((Array_14047DF50*)pThis);
        sub_0000000140534850(pThis, pOther);
    }
    sub_0000000140534260((Array_140534970*)pThis->aEntries[0].aObject, (Array_140534970*)pOther->aEntries[0].aObject);
    pThis->aEntries[0].bFlag = pOther->aEntries[0].bFlag;
    sub_0000000140534260((Array_140534970*)pThis->aEntries[1].aObject, (Array_140534970*)pOther->aEntries[1].aObject);
    pThis->aEntries[1].bFlag = pOther->aEntries[1].bFlag;
    sub_0000000140534260((Array_140534970*)pThis->aEntries[2].aObject, (Array_140534970*)pOther->aEntries[2].aObject);
    pThis->aEntries[2].bFlag = pOther->aEntries[2].bFlag;
    Array_1405346D0* pOtherArray = &pOther->tArray;
    Array_1405346D0* pArray = &pThis->tArray;
    if (pArray != pOtherArray)
    {
        sub_0000000140548680(pArray->pData, pArray->pData + pArray->nSize);
        if (pArray->nCapacity >= 0)
        {
            void* pMemory = pArray->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pArray->pData = nullptr;
        }
        sub_00000001405346D0(pArray, pOtherArray);
    }
    return pThis;
}
