struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IChild_1413DE480
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Message_1413DE480
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    long long nSize;                        // 0x10
    long long nCapacity;                    // 0x18  negative: the buffer is not owned
    char unk0x20[0x38 - 0x20];
    IChild_1413DE480* pChild;               // 0x38
};

extern const char g_0000000141807290[];             // 0x0000000141807290
extern const char g_000000014176C5F0[];             // 0x000000014176C5F0
extern Message_1413DE480* g_0000000141E10708;       // 0x0000000141E10708  the default instance

// Destructor: deletes the owned sub-object (the default instance owns none), frees the owned buffer at 0x08, and
// leaves the base vtable in place.
// 0x00000001413DE480
void sub_00000001413DE480(Message_1413DE480* pMessage)
{
    Message_1413DE480* pDefault = g_0000000141E10708;
    pMessage->pVtbl = g_0000000141807290;
    if (pMessage != pDefault && pMessage->pChild)
        pMessage->pChild->DeletingDestructor(1);
    if (pMessage->nCapacity >= 0)
    {
        void* pData = pMessage->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    pMessage->pVtbl = g_000000014176C5F0;
}
