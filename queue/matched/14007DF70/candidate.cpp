struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Path_14007DF70
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10 (top bit: inline buffer)
    char szBuffer[0x108];           // 0x18

    ~Path_14007DF70()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

Path_14007DF70 sub_000000014007DCA0();   // 0x000000014007DCA0

// 0x000000014007DF70
bool sub_000000014007DF70()
{
    return sub_000000014007DCA0().nSize != 0;
}
