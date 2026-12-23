struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140236B00
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_140236B00()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }

    ~String_140236B00()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Key_140C12500
{
    int nKind;                      // 0x00
    String_140236B00 tText;         // 0x08
};

struct Text_140C59100
{
    char* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];             // 0x18

    ~Text_140C59100()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Source_140236B00
{
    Text_140C59100 sub_0000000140C1C950();   // 0x0000000140C1C950
};
struct TextView_140C12500;
struct Owner_140C12500
{
    void Queue(const Key_140C12500& tKey, const TextView_140C12500& tText);   // 0x0000000140C12500
};

// Posts a kind-10 message with the text kept at +0x516430 of the context to its queue at +0x50BAC0, when there is any.
// 0x0000000140C59100
void sub_0000000140C59100()
{
    Text_140C59100 tText = ((Source_140236B00*)((char*)sub_0000000140C062C0() + 0x516430))->sub_0000000140C1C950();
    if (tText.nCount > 0)
    {
        Key_140C12500 tMessage;
        tMessage.nKind = 10;
        ((Owner_140C12500*)((char*)sub_0000000140C062C0() + 0x50BAC0))->Queue(*(const Key_140C12500*)(&tMessage), *(const TextView_140C12500*)(reinterpret_cast<TextView_140C12500*>(&tText)));
    }
}
