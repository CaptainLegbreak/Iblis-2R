struct IAllocator_1408D6DB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Object_1408D77E0;
void sub_00000001408D77E0(Object_1408D77E0* pObject);   // 0x00000001408D77E0

struct Array_1408D6EE0
{
    Object_1408D77E0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit: the storage is not owned
};

void* sub_00000001408D6EE0(Array_1408D6EE0* pArray, unsigned long long nMinimum);   // 0x00000001408D6EE0
void sub_00000001408D7550(Object_1408D77E0* pFirst, Object_1408D77E0* pLast, void* pDest);   // 0x00000001408D7550

inline Object_1408D77E0* At_1408D6DB0(Object_1408D77E0* pData, unsigned long long nIndex)
{
    return reinterpret_cast<Object_1408D77E0*>(reinterpret_cast<char*>(pData) + nIndex * 0x68);
}

// Grows the array of 0x68-byte objects to hold at least nCount: moves them into new storage, destroys the old ones and
// frees the old storage when it was owned.
// 0x00000001408D6DB0
void sub_00000001408D6DB0(Array_1408D6EE0* pThis, unsigned long long nCount)
{
    if (nCount <= (pThis->nCapacity & 0x7FFFFFFFFFFFFFFF))
        return;
    void* pNew = sub_00000001408D6EE0(pThis, nCount);
    sub_00000001408D7550(pThis->pData, At_1408D6DB0(pThis->pData, pThis->nSize), pNew);
    Object_1408D77E0* pEnd = At_1408D6DB0(pThis->pData, pThis->nSize);
    for (Object_1408D77E0* p = pThis->pData; p != pEnd; p = At_1408D6DB0(p, 1))
        sub_00000001408D77E0(p);
    if ((long long)pThis->nCapacity >= 0 && pThis->pData)
        reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Free(pThis->pData);
    pThis->pData = static_cast<Object_1408D77E0*>(pNew);
    pThis->nCapacity = pThis->nCapacity & 0x7FFFFFFFFFFFFFFF;
}
