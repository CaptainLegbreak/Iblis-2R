struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


struct String_140CD0C40
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10

    ~String_140CD0C40()
    {
        if (nCapacity >= 0)
        {
            char* pOwned = pData;
            sub_0000000140B3AC60()->Free(pOwned);
        }
    }
};

struct Node_140CD0C40
{
    void* _unk00[4];            // 0x00
    String_140CD0C40 tFirst;    // 0x20
    void* _unk38[2];            // 0x38
    String_140CD0C40 tSecond;   // 0x48
    void* _unk60[8];            // 0x60
    String_140CD0C40 tThird;    // 0xA0
};

// 0x0000000140CD0C40
void sub_0000000140CD0C40(void* pOwner, Node_140CD0C40* pNode)
{
    pNode->~Node_140CD0C40();
    sub_0000000140B3AC60()->Free(pNode);
}
