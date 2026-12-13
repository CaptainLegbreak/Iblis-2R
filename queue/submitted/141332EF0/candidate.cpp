// 0x0000000141332EF0  lane 2r-djd1
// Builds the result for the object's handle at 0x50 and returns its 16-bit field at 0x34, then discards it.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_0000000141332E80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, bit 63 set while the text is inline
    char aInline[16];                       // 0x18

    ~String_0000000141332E80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Result_0000000141332E80
{
    int nCode;                              // 0x00
    String_0000000141332E80 tText;          // 0x08
    int n30;                                // 0x30
    unsigned short n34;                     // 0x34
};

struct Object_0000000141332E80
{
    unsigned char aUnknown00[0x50];
    void* pHandle;                          // 0x50
};

Result_0000000141332E80 sub_0000000141346120(void* pHandle);   // 0x0000000141346120

// 0x0000000141332EF0
unsigned short sub_0000000141332EF0(Object_0000000141332E80* pThis)
{
    return sub_0000000141346120(pThis->pHandle).n34;
}
