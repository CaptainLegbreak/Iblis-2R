struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A blz-style buffer: freed only when the capacity's top bit is clear (the buffer is owned).
struct Buffer_140488630
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
};

struct Entry_140488630
{
    char unk0x00[0x08];
    Buffer_140488630 tBuffer;   // 0x08
    char unk0x20[0x58];

    ~Entry_140488630()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pData = tBuffer.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
};

struct EntryArray_140488630
{
    Entry_140488630* pData;         // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10

    Entry_140488630* begin() { return pData; }
    Entry_140488630* end() { return pData + nSize; }
};

// Destroys every entry (freeing its owned buffer), then frees the array's own buffer if it owns it.
// 0x0000000140488630
void sub_0000000140488630(EntryArray_140488630* pArray)
{
    for (Entry_140488630& entry : *pArray)
        entry.~Entry_140488630();
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}
