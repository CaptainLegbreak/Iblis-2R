struct IAllocator_1408658B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Object_1408662E0;
void sub_00000001408662E0(Object_1408662E0* pObject);   // 0x00000001408662E0

struct Array_1408659E0
{
    Object_1408662E0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit: the storage is not owned
};

void* sub_00000001408659E0(Array_1408659E0* pArray, unsigned long long nMinimum);   // 0x00000001408659E0
void sub_0000000140866050(Object_1408662E0* pFirst, Object_1408662E0* pLast, void* pDest);   // 0x0000000140866050

inline Object_1408662E0* At_1408658B0(Object_1408662E0* pData, unsigned long long nIndex)
{
    return reinterpret_cast<Object_1408662E0*>(reinterpret_cast<char*>(pData) + nIndex * 0x68);
}

// Grows the array of 0x68-byte objects to hold at least nCount: moves them into new storage, destroys the old ones and
// frees the old storage when it was owned.
// 0x00000001408658B0
void sub_00000001408658B0(Array_1408659E0* pThis, unsigned long long nCount)
{
    if (nCount <= (pThis->nCapacity & 0x7FFFFFFFFFFFFFFF))
        return;
    void* pNew = sub_00000001408659E0(pThis, nCount);
    sub_0000000140866050(pThis->pData, At_1408658B0(pThis->pData, pThis->nSize), pNew);
    Object_1408662E0* pEnd = At_1408658B0(pThis->pData, pThis->nSize);
    for (Object_1408662E0* p = pThis->pData; p != pEnd; p = At_1408658B0(p, 1))
        sub_00000001408662E0(p);
    if ((long long)pThis->nCapacity >= 0 && pThis->pData)
        reinterpret_cast<IAllocator_1408658B0*>(&g_0000000141C1DCD0)->Free(pThis->pData);
    pThis->pData = static_cast<Object_1408662E0*>(pNew);
    pThis->nCapacity = pThis->nCapacity & 0x7FFFFFFFFFFFFFFF;
}
