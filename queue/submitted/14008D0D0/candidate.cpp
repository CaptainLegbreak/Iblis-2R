struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Path_14008D0D0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10 (top bit: inline buffer)
    char szBuffer[0x108];           // 0x18

    ~Path_14008D0D0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

Path_14008D0D0 sub_000000014008CE00();   // 0x000000014008CE00

// 0x000000014008D0D0
bool sub_000000014008D0D0()
{
    return sub_000000014008CE00().nSize != 0;
}
