// Builds the result for the object's handle at 0x50, discards it (its string goes back to the allocator when it
// owns heap storage) and returns the int at address 4, which the original reads from a pointer the compiler knew was null.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_00000001412AC3B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, bit 63 set while the text is inline
    char aInline[16];                       // 0x18

    ~String_00000001412AC3B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Result_00000001412AC3B0
{
    int nCode;                              // 0x00
    String_00000001412AC3B0 tText;          // 0x08
    int n30;                                // 0x30
    short n34;                              // 0x34
};

struct Status_00000001412AC3B0
{
    int n0;
    int nValue;                             // 0x04
};

struct Object_00000001412AC3B0
{
    unsigned char aUnknown00[0x50];
    void* pHandle;                          // 0x50
};

Result_00000001412AC3B0 sub_00000001412BF430(void* pHandle);   // 0x00000001412BF430

// 0x00000001412AC3B0
int sub_00000001412AC3B0(Object_00000001412AC3B0* pThis)
{
    Result_00000001412AC3B0 tResult = sub_00000001412BF430(pThis->pHandle);
    const Status_00000001412AC3B0* pStatus = 0;
    return pStatus->nValue;
}
