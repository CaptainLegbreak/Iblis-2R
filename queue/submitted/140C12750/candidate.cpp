struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Field_140C12750
{
    Buffer tBuffer;                         // 0x00
    char unk0x18[0x10];
};

struct Optional_140C12750
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08
    char unk0x09[7];
};

struct Record_140C12750
{
    void* pUnk00;                           // 0x00
    Field_140C12750 aFields[3];             // 0x08
    Optional_140C12750 aOptions[4];         // 0x80
};

// Destroys the record: clears its four optional values, then frees the three buffers it owns, last first.
// 0x0000000140C12750
void sub_0000000140C12750(Record_140C12750* pRecord)
{
    pRecord->aOptions[3].bHasValue = false;
    pRecord->aOptions[2].bHasValue = false;
    pRecord->aOptions[1].bHasValue = false;
    pRecord->aOptions[0].bHasValue = false;
    FreeBuffer(pRecord->aFields[2].tBuffer);
    FreeBuffer(pRecord->aFields[1].tBuffer);
    FreeBuffer(pRecord->aFields[0].tBuffer);
}
