struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct TextView_14131BB40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[16];                       // 0x18

    TextView_14131BB40()
    {
        nSize = 0;
        pData = aInline;
        *reinterpret_cast<unsigned long long*>(&pData + 2) = 0x800000000000000Full;
        pData[0] = 0;
    }
    ~TextView_14131BB40()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Address_141346120
{
    int nCode;                              // 0x00
    TextView_14131BB40 tText;                 // 0x08
    int n30 = 0;                            // 0x30
    short n34 = 0;                          // 0x34
};

Address_141346120 sub_0000000141346120(const TextView_14131BB40* pText);   // 0x0000000141346120

struct Source_14139F360
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B();
    virtual void Slot0C(); virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F();
    virtual TextView_14131BB40 GetName();     // 0x80
};

struct Inner_14139F360
{
    char unk0x00[0x18];
    Source_14139F360* pSource;              // 0x18
};

struct Object_14139F360
{
    char unk0x00[0xA0];
    Inner_14139F360* pInner;                // 0xA0

    Address_141346120 Describe();
};

// Builds the result for the inner source's name, or an empty result when there is none.
// 0x000000014139F360
Address_141346120 Object_14139F360::Describe()
{
    if (pInner)
        return sub_0000000141346120(&pInner->pSource->GetName());
    return Address_141346120();
}
