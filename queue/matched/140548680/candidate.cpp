// Destroys a range of records, each of which owns one buffer: frees the buffer unless it is borrowed.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Record_140548680
{
    char pad0[0x50];
    void* pData;               // +0x50
    unsigned long long nSize;
    long long nCapacity;       // negative when the buffer is borrowed
    char padEnd[0xC0 - 0x50 - 0x18];
};

// 0x0000000140548680
void sub_0000000140548680(Record_140548680* pBegin, Record_140548680* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nCapacity >= 0)
        {
            void* pData = pBegin->pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
}
