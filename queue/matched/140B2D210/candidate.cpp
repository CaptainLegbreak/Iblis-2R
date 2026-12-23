// Frees everything the container holds: destroys the table's entries and frees the table, frees the second buffer,
// frees each element's buffer through its own allocator, then frees the element array.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owned_0000000140B2D210
{
    IAllocator_415AEB00* pAllocator;        // 0x00
    void* pData;                            // 0x08

    void Release() { pAllocator->Free(pData); }
};

struct Element_0000000140B2D210
{
    char a00[0x18];
    Owned_0000000140B2D210 tOwned;          // 0x18
    char a28[0x08];
};

struct Container_0000000140B2D210
{
    char a00[0x08];
    IAllocator_415AEB00* pElementAllocator; // 0x08
    Element_0000000140B2D210* pElements;    // 0x10
    unsigned int nElements;                 // 0x18
    char a1C[0x04];
    IAllocator_415AEB00* pBufferAllocator;  // 0x20
    void* pBuffer;                          // 0x28
    char a30[0x08];
    IAllocator_415AEB00* pTableAllocator;   // 0x38
    void* pTable;                           // 0x40
    unsigned int nTable;                    // 0x48
};

struct Group_140B2E1E0;
void sub_0000000140B2E1E0(Group_140B2E1E0* pGroups, unsigned int nGroups);   // 0x0000000140B2E1E0

// 0x0000000140B2D210
void sub_0000000140B2D210(Container_0000000140B2D210* pThis)
{
    sub_0000000140B2E1E0((Group_140B2E1E0*)pThis->pTable, pThis->nTable);
    pThis->pTableAllocator->Free(pThis->pTable);
    pThis->pBufferAllocator->Free(pThis->pBuffer);
    unsigned int nElements = pThis->nElements;
    Element_0000000140B2D210* pElements = pThis->pElements;
    for (unsigned int i = 0; i < nElements; ++i)
        pElements[i].tOwned.Release();
    pThis->pElementAllocator->Free(pThis->pElements);
}
