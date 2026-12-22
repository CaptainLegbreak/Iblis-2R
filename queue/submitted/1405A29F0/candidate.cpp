struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1404CA380;
void sub_00000001404CA380(Array_1404CA380* pArray);   // 0x00000001404CA380
struct Object_1405A28F0;
Object_1405A28F0* sub_00000001405A2B90(Object_1405A28F0* pThis, Object_1405A28F0* pOther);   // 0x00000001405A2B90

struct Record_1405B7150
{
    char a[0xC0];
};
void sub_00000001405B7150(Record_1405B7150* pBegin, Record_1405B7150* pEnd);   // 0x00000001405B7150

struct Entry_1405A29F0
{
    void* aObject[0x24];                // 0x00, an Object_1405A28F0
    bool bFlag;                         // 0x120
};

// Records of 0xC0 bytes; the capacity's top bit marks storage it does not own.
struct SmallArray_1405A2830
{
    Record_1405B7150* pData;            // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};

struct Outer_1405A2830
{
    void* pFirst;                       // 0x000
    void* pLast;                        // 0x008
    void* pCapacity;                    // 0x010
    Entry_1405A29F0 aEntries[3];        // 0x018
    SmallArray_1405A2830 tArray;        // 0x390
};

void sub_00000001405A3180(Outer_1405A2830* pThis, Outer_1405A2830* pOther);   // 0x00000001405A3180
void sub_00000001405A3000(SmallArray_1405A2830* pThis, SmallArray_1405A2830* pOther);   // 0x00000001405A3000

// Move assignment, the counterpart of the move constructor 0x1405A2830: the vector, the three entries with their
// flags, then the small array (its records destroyed and its storage freed first).
// 0x00000001405A29F0
Outer_1405A2830* sub_00000001405A29F0(Outer_1405A2830* pThis, Outer_1405A2830* pOther)
{
    if (pThis != pOther)
    {
        sub_00000001404CA380((Array_1404CA380*)pThis);
        sub_00000001405A3180(pThis, pOther);
    }
    sub_00000001405A2B90((Object_1405A28F0*)pThis->aEntries[0].aObject, (Object_1405A28F0*)pOther->aEntries[0].aObject);
    pThis->aEntries[0].bFlag = pOther->aEntries[0].bFlag;
    sub_00000001405A2B90((Object_1405A28F0*)pThis->aEntries[1].aObject, (Object_1405A28F0*)pOther->aEntries[1].aObject);
    pThis->aEntries[1].bFlag = pOther->aEntries[1].bFlag;
    sub_00000001405A2B90((Object_1405A28F0*)pThis->aEntries[2].aObject, (Object_1405A28F0*)pOther->aEntries[2].aObject);
    pThis->aEntries[2].bFlag = pOther->aEntries[2].bFlag;
    SmallArray_1405A2830* pOtherArray = &pOther->tArray;
    SmallArray_1405A2830* pArray = &pThis->tArray;
    if (pArray != pOtherArray)
    {
        sub_00000001405B7150(pArray->pData, pArray->pData + pArray->nSize);
        if (pArray->nCapacity >= 0)
        {
            void* pMemory = pArray->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pArray->pData = nullptr;
        }
        sub_00000001405A3000(pArray, pOtherArray);
    }
    return pThis;
}
