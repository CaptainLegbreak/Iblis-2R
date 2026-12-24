struct Array_140534970;
Array_140534970* sub_0000000140533FC0(Array_140534970* pThis, Array_140534970* pOther);   // 0x0000000140533FC0

struct Entry_140533F00
{
    void* aObject[0x24];                // 0x00, an Array_140534970
    bool bFlag;                         // 0x120
};

struct Array_1405346D0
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

struct Array_140534850
{
    void* pFirst;                       // 0x000
    void* pLast;                        // 0x008
    void* pCapacity;                    // 0x010
    Entry_140533F00 aEntries[3];        // 0x018
    Array_1405346D0 tArray;        // 0x390
};

void sub_0000000140534850(Array_140534850* pThis, Array_140534850* pOther);   // 0x0000000140534850
void sub_00000001405346D0(Array_1405346D0* pThis, Array_1405346D0* pOther);   // 0x00000001405346D0

// Move-constructs the object: the vector, the three entries with their flags, then the small array.
// 0x0000000140533F00
Array_140534850* sub_0000000140533F00(Array_140534850* pThis, Array_140534850* pOther)
{
    pThis->pFirst = 0;
    pThis->pLast = 0;
    pThis->pCapacity = 0;
    sub_0000000140534850(pThis, pOther);
    sub_0000000140533FC0((Array_140534970*)pThis->aEntries[0].aObject, (Array_140534970*)pOther->aEntries[0].aObject);
    pThis->aEntries[0].bFlag = pOther->aEntries[0].bFlag;
    sub_0000000140533FC0((Array_140534970*)pThis->aEntries[1].aObject, (Array_140534970*)pOther->aEntries[1].aObject);
    pThis->aEntries[1].bFlag = pOther->aEntries[1].bFlag;
    sub_0000000140533FC0((Array_140534970*)pThis->aEntries[2].aObject, (Array_140534970*)pOther->aEntries[2].aObject);
    pThis->aEntries[2].bFlag = pOther->aEntries[2].bFlag;
    pThis->tArray.Init();
    sub_00000001405346D0(&pThis->tArray, &pOther->tArray);
    return pThis;
}
