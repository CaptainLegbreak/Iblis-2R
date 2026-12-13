struct GlobalAllocator_1405A2E40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_1405B7240
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char pad_18[0x98 - 0x18];
};

struct Array_1405A2E40
{
    Element_1405B7240* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

void sub_00000001405B7240(Element_1405B7240* pBegin, Element_1405B7240* pEnd);   // 0x00000001405B7240
void sub_00000001405A3640(Array_1405A2E40* pArray, Array_1405A2E40* pOther);   // 0x00000001405A3640

// Move assignment: unless it is the same array, destroys the elements, frees owned storage, then takes the other's.
// 0x00000001405A2E40
Array_1405A2E40* sub_00000001405A2E40(Array_1405A2E40* pArray, Array_1405A2E40* pOther)
{
    if (pArray != pOther)
    {
        sub_00000001405B7240(pArray->pData, pArray->pData + pArray->nCount);
        if (pArray->nCapacity >= 0)
        {
            if (pArray->pData)
                reinterpret_cast<GlobalAllocator_1405A2E40*>(&g_0000000141D0CEA0)->Free(pArray->pData);
            pArray->pData = nullptr;
        }
        sub_00000001405A3640(pArray, pOther);
    }
    return pArray;
}
