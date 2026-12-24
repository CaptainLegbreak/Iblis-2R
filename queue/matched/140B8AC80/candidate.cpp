// Copies the optional text into a temporary owned string (when present), converts it into the result with
// 0x140118C00, then frees the temporary's storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct String_140B8AC80
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10, negative: storage not owned
    unsigned char pad18[0x10];
};

struct Result_140B8AC80
{
    unsigned char a[0x10];
    Result_140B8AC80();
    Result_140B8AC80(const Result_140B8AC80& rOther);
};

struct OptionalString_140B8AC80
{
    Result_140B8AC80 sub_0000000140118C00();   // 0x0000000140118C00

    String_140B8AC80 tValue;     // 0x00
    bool bHasValue;              // 0x28

    ~OptionalString_140B8AC80()
    {
        if (bHasValue && tValue.nCapacity >= 0)
        {
            void* pMemory = tValue.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};


// 0x0000000140B8AC80
Result_140B8AC80 sub_0000000140B8AC80(const OptionalString_140B8AC80& rSource)
{
    OptionalString_140B8AC80 tText;
    tText.bHasValue = rSource.bHasValue;
    if (tText.bHasValue)
        sub_000000014005CDB0(&tText.tValue, rSource.tValue.pData, rSource.tValue.nSize);
    return tText.sub_0000000140118C00();
}
