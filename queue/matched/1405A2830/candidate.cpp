struct Object_1405A28F0;
Object_1405A28F0* sub_00000001405A28F0(Object_1405A28F0* pThis, Object_1405A28F0* pOther);   // 0x00000001405A28F0

struct Entry_1405A2830
{
    void* aObject[0x24];                // 0x00, an Object_1405A28F0
    bool bFlag;                         // 0x120
};

struct SmallArray_1405A2830
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10, top bit: pData is the inline storage
    void* pUnknown18;                   // 0x18
    char aInline[0x20];                 // 0x20

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x8000000000000004;
    }
};

struct Outer_1405A2830
{
    void* pFirst;                       // 0x000
    void* pLast;                        // 0x008
    void* pCapacity;                    // 0x010
    Entry_1405A2830 aEntries[3];        // 0x018
    SmallArray_1405A2830 tArray;        // 0x390
};

void sub_00000001405A3180(Outer_1405A2830* pThis, Outer_1405A2830* pOther);   // 0x00000001405A3180
void sub_00000001405A3000(SmallArray_1405A2830* pThis, SmallArray_1405A2830* pOther);   // 0x00000001405A3000

// Move-constructs the object: the vector, the three entries with their flags, then the small array.
// 0x00000001405A2830
Outer_1405A2830* sub_00000001405A2830(Outer_1405A2830* pThis, Outer_1405A2830* pOther)
{
    pThis->pFirst = 0;
    pThis->pLast = 0;
    pThis->pCapacity = 0;
    sub_00000001405A3180(pThis, pOther);
    sub_00000001405A28F0((Object_1405A28F0*)pThis->aEntries[0].aObject, (Object_1405A28F0*)pOther->aEntries[0].aObject);
    pThis->aEntries[0].bFlag = pOther->aEntries[0].bFlag;
    sub_00000001405A28F0((Object_1405A28F0*)pThis->aEntries[1].aObject, (Object_1405A28F0*)pOther->aEntries[1].aObject);
    pThis->aEntries[1].bFlag = pOther->aEntries[1].bFlag;
    sub_00000001405A28F0((Object_1405A28F0*)pThis->aEntries[2].aObject, (Object_1405A28F0*)pOther->aEntries[2].aObject);
    pThis->aEntries[2].bFlag = pOther->aEntries[2].bFlag;
    pThis->tArray.Init();
    sub_00000001405A3000(&pThis->tArray, &pOther->tArray);
    return pThis;
}
