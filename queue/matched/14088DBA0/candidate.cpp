struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Element_14088E0C0;
void sub_000000014088E0C0(Element_14088E0C0* pFirst, Element_14088E0C0* pLast);   // 0x000000014088E0C0

struct sub_000000014088DBA0_Entry
{
    char aData[0xC0];
};

struct sub_000000014088DBA0_Array
{
    sub_000000014088DBA0_Entry* pData;   // 0x00
    long long nCount;                    // 0x08
    long long nCapacity;                 // 0x10
};

// 0x000000014088DBA0
void sub_000000014088DBA0(sub_000000014088DBA0_Array* pArray)
{
    sub_000000014088E0C0((Element_14088E0C0*)pArray->pData, (Element_14088E0C0*)(pArray->pData + pArray->nCount));
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
