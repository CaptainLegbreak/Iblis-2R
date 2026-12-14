struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A blz-style buffer: freed only when the capacity's top bit is clear (the buffer is owned).
struct Buffer_1406C4F80
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
};

struct Entry_1406C4F80
{
    char unk0x00[0x10];
    Buffer_1406C4F80 tBuffer;   // 0x10
    char unk0x28[0x10];

    ~Entry_1406C4F80()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pData = tBuffer.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
};

struct EntryArray_1406C4F80
{
    Entry_1406C4F80* pData;         // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10

    Entry_1406C4F80* begin() { return pData; }
    Entry_1406C4F80* end() { return pData + nSize; }
};

// Destroys every entry (freeing its owned buffer), then frees the array's own buffer if it owns it.
// 0x00000001406C4F80
void sub_00000001406C4F80(EntryArray_1406C4F80* pArray)
{
    for (Entry_1406C4F80& entry : *pArray)
        entry.~Entry_1406C4F80();
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
