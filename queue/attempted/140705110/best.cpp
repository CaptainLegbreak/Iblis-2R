struct Inner_1405A26B0;
void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc); // 0x0000000140088E90

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1405381C0;
struct Element_1405381C0
{
    char aData00[0x08];             // 0x00
    void* pObject;                  // 0x08
    RefCount_1405381C0* pRep;       // 0x10
};
void sub_00000001405381C0(Element_1405381C0* pFirst, Element_1405381C0* pLast);   // 0x00000001405381C0

struct Array_140705110
{
    Element_1405381C0* pData;   // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned
    unsigned char bFlag;            // 0x18

    void Release()
    {
        sub_00000001405381C0(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            sub_0000000140BB4BD0()->Free(pData);
            pData = 0;
        }
    }
};

void sub_0000000140705870(Array_140705110* pDst, Array_140705110* pSrc);   // 0x0000000140705870

struct Object_140705110
{
    char inner00[0xB8];             // 0x00, assigned by 0x140088E90
    Array_140705110 tArray;         // 0xB8
};

// Assignment: the inner part through 0x140088E90, then the array is emptied and freed, takes the other's contents
// through 0x140705870, and copies its flag.
// 0x0000000140705110
Object_140705110* sub_0000000140705110(Object_140705110* pThis, Object_140705110* pOther)
{
    sub_0000000140088E90(reinterpret_cast<Inner_1405A26B0*>(pThis->inner00), reinterpret_cast<Inner_1405A26B0*>(pOther->inner00));
    Array_140705110* pArray = &pThis->tArray;
    pArray->Release();
    sub_0000000140705870(pArray, &pOther->tArray);
    pArray->bFlag = pOther->tArray.bFlag;
    return pThis;
}
