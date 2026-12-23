struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Handle_14061F160
{
    int nId;                                // 0x00
    short nGroup;                           // 0x04
    short nVersion;                         // 0x06
};
static const Handle_14061F160 g_0000000141658BC0 = { -1, 0, -1 };   // 0x0000000141658BC0

// An owned handle; the constant is the invalid handle.
struct Entry_14061F160
{
    Handle_14061F160 tHandle;                       // 0x00

    ~Entry_14061F160() { tHandle = g_0000000141658BC0; }
};

struct HandleArray_14061F160
{
    Entry_14061F160* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

static inline void Destroy_14061F160(Entry_14061F160* pFirst, Entry_14061F160* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_14061F160();
}

// Destroys the handles, frees the storage when owned and clears the data pointer.
// 0x000000014061F160
void sub_000000014061F160(HandleArray_14061F160* pArray)
{
    Destroy_14061F160(pArray->pData, pArray->pData + pArray->nCount);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
