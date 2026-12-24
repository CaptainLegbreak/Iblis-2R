// Stores the received value and, when it is above 1, calls the allocator's Free with no block.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

#pragma pack(push, 1)
struct Message
{
    unsigned char nType;
    unsigned int nValue;
};
#pragma pack(pop)

extern unsigned int g_0000000141DD2384;   // 0x0000000141DD2384

// 0x00000001400E4490
void sub_00000001400E4490(Message* pMessage)
{
    unsigned int nValue = pMessage->nValue;
    g_0000000141DD2384 = nValue;
    if (nValue > 1)
    {
        sub_0000000140B3AC60()->Free(nullptr);
    }
}
