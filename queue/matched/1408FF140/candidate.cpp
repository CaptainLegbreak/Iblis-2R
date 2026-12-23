struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Element_1408FF660;
void sub_00000001408FF660(Element_1408FF660* pFirst, Element_1408FF660* pLast);   // 0x00000001408FF660

struct sub_00000001408FF140_Entry
{
    char aData[0xC0];
};

struct sub_00000001408FF140_Array
{
    sub_00000001408FF140_Entry* pData;   // 0x00
    long long nCount;                    // 0x08
    long long nCapacity;                 // 0x10
};

// 0x00000001408FF140
void sub_00000001408FF140(sub_00000001408FF140_Array* pArray)
{
    sub_00000001408FF660((Element_1408FF660*)pArray->pData, (Element_1408FF660*)(pArray->pData + pArray->nCount));
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
