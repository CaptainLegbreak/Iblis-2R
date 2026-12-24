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
struct Buffer_1406556A0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
};

struct Entry_1406556A0
{
    char unk0x00[0x10];
    Buffer_1406556A0 tBuffer;   // 0x10
    char unk0x28[0x10];

    ~Entry_1406556A0()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pData = tBuffer.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
};

struct EntryArray_1406556A0
{
    Entry_1406556A0* pData;         // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10

    Entry_1406556A0* begin() { return pData; }
    Entry_1406556A0* end() { return pData + nSize; }
};

// Destroys every entry (freeing its owned buffer), then frees the array's own buffer if it owns it.
// 0x00000001406556A0
void sub_00000001406556A0(EntryArray_1406556A0* pArray)
{
    for (Entry_1406556A0& entry : *pArray)
        entry.~Entry_1406556A0();
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}
