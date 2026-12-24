struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IChild_14134FB00
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Message_14134FB00
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    long long nSize;                        // 0x10
    long long nCapacity;                    // 0x18  negative: the buffer is not owned
    char unk0x20[0x38 - 0x20];
    IChild_14134FB00* pChild;               // 0x38
};

extern const char g_000000014171A268[];             // 0x000000014171A268
extern const char g_000000014167F0C8[];             // 0x000000014167F0C8
static Message_14134FB00* g_0000000141D21580;       // 0x0000000141D21580  the default instance

// Destructor: deletes the owned sub-object (the default instance owns none), frees the owned buffer at 0x08, and
// leaves the base vtable in place.
// 0x000000014134FB00
void sub_000000014134FB00(Message_14134FB00* pMessage)
{
    Message_14134FB00* pDefault = g_0000000141D21580;
    pMessage->pVtbl = g_000000014171A268;
    if (pMessage != pDefault && pMessage->pChild)
        pMessage->pChild->DeletingDestructor(1);
    if (pMessage->nCapacity >= 0)
    {
        void* pData = pMessage->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    pMessage->pVtbl = g_000000014167F0C8;
}
