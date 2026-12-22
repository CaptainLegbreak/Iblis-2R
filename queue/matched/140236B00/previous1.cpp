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

struct Message_140236B00
{
    int nKind;                      // 0x00
    String_140236B00 tText;         // 0x08
};

struct Object_140236B00
{
    void* pUnknown00;
    unsigned long long nCount;      // 0x08
};

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C12500(void* pQueue, Message_140236B00* pMessage, Object_140236B00* pObject);   // 0x0000000140C12500

// Posts a kind-10 message about the object to the queue at +0x50BAC0 of the returned context, when it holds anything.
// 0x0000000140236B00
void sub_0000000140236B00(Object_140236B00* pObject)
{
    if (pObject->nCount > 0)
    {
        Message_140236B00 tMessage;
        tMessage.nKind = 10;
        sub_0000000140C12500((char*)sub_0000000140C062C0() + 0x50BAC0, &tMessage, pObject);
    }
}
