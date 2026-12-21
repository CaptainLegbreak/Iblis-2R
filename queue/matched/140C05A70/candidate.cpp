// Copies the optional text into a temporary owned string (when present), converts it into the result with
// 0x14008DCB0, then frees the temporary's storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct String_140C05A70
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10, negative: storage not owned
    unsigned char pad18[0x10];
};

struct Result_140C05A70
{
    unsigned char a[0x10];
    Result_140C05A70();
    Result_140C05A70(const Result_140C05A70& rOther);
};

struct OptionalString_140C05A70
{
    Result_140C05A70 sub_000000014008DCB0();   // 0x000000014008DCB0

    String_140C05A70 tValue;     // 0x00
    bool bHasValue;              // 0x28

    ~OptionalString_140C05A70()
    {
        if (bHasValue && tValue.nCapacity >= 0)
        {
            void* pMemory = tValue.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};


// 0x0000000140C05A70
Result_140C05A70 sub_0000000140C05A70(const OptionalString_140C05A70& rSource)
{
    OptionalString_140C05A70 tText;
    tText.bHasValue = rSource.bHasValue;
    if (tText.bHasValue)
        sub_000000014005CDA0(&tText.tValue, rSource.tValue.pData, rSource.tValue.nSize);
    return tText.sub_000000014008DCB0();
}
