struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Handle_1405AF810
{
    int nId;                                // 0x00
    short nGroup;                           // 0x04
    short nVersion;                         // 0x06
};
static const Handle_1405AF810 g_0000000141576E20 = { -1, 0, -1 };   // 0x0000000141576E20

// An owned handle; the constant is the invalid handle.
struct Entry_1405AF810
{
    Handle_1405AF810 tHandle;                       // 0x00

    ~Entry_1405AF810() { tHandle = g_0000000141576E20; }
};

struct HandleArray_1405AF810
{
    Entry_1405AF810* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

static inline void Destroy_1405AF810(Entry_1405AF810* pFirst, Entry_1405AF810* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_1405AF810();
}

// Destroys the handles, frees the storage when owned and clears the data pointer.
// 0x00000001405AF810
void sub_00000001405AF810(HandleArray_1405AF810* pArray)
{
    Destroy_1405AF810(pArray->pData, pArray->pData + pArray->nCount);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
