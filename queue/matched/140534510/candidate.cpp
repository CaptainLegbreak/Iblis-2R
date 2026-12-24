struct GlobalAllocator_140534510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_140548770
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char pad_18[0x98 - 0x18];
};

struct Array_140534510
{
    Element_140548770* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

void sub_0000000140548770(Element_140548770* pBegin, Element_140548770* pEnd);   // 0x0000000140548770
void sub_0000000140534D10(Array_140534510* pArray, Array_140534510* pOther);   // 0x0000000140534D10

// Move assignment: unless it is the same array, destroys the elements, frees owned storage, then takes the other's.
// 0x0000000140534510
Array_140534510* sub_0000000140534510(Array_140534510* pArray, Array_140534510* pOther)
{
    if (pArray != pOther)
    {
        sub_0000000140548770(pArray->pData, pArray->pData + pArray->nCount);
        if (pArray->nCapacity >= 0)
        {
            if (pArray->pData)
                reinterpret_cast<GlobalAllocator_140534510*>(&g_0000000141C1DCD0)->Free(pArray->pData);
            pArray->pData = nullptr;
        }
        sub_0000000140534D10(pArray, pOther);
    }
    return pArray;
}
