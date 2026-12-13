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
struct Member_1410FEE00
{
    char aData[0x80];
};
void sub_00000001407C28C0(Member_1410FEE00* pMember);   // 0x00000001407C28C0
struct Record_1410FEE00
{
    Buffer tFirst;                     // 0x00
    char aPad18[0x10];
    Member_1410FEE00 tMember;          // 0x28
    Buffer tLast;                      // 0xA8
};
// Destroys the record's members in reverse order: the last buffer, the member at 0x28, then the first buffer.
// 0x00000001410FEE00
void sub_00000001410FEE00(Record_1410FEE00* pRecord)
{
    FreeBuffer(pRecord->tLast);
    sub_00000001407C28C0(&pRecord->tMember);
    FreeBuffer(pRecord->tFirst);
}
