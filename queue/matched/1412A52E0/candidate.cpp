// Destroys the member at +0x38, then frees the buffer at +0x10 when the buffer is owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60

struct OwnedBufferHolder_1412A52E0
{
    char unk0x00[0x10];          // 0x00
    void* pData;                 // 0x10
    unsigned long long nSize;    // 0x18
    unsigned long long nCapacity;   // 0x20, the top bit marks a buffer that is not owned
    char unk0x28[0x10];          // 0x28
    char member[8];              // 0x38
};

// 0x00000001412A52E0
void sub_00000001412A52E0(OwnedBufferHolder_1412A52E0* pHolder)
{
    sub_0000000141298C60((Owner_0000000141298C60*)pHolder->member);
    if (pHolder->nCapacity & 0x8000000000000000ull)
        return;
    void* pMemory = pHolder->pData;
    sub_0000000140B3AC60()->Free(pMemory);
}
