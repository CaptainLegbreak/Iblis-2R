struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_1401F1DB0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_1401F1DB0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }

    ~String_1401F1DB0()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Key_140B97840
{
    int nKind;                      // 0x00
    String_1401F1DB0 tText;         // 0x08
};

struct TextView_140B97840
{
    void* pUnknown00;
    unsigned long long nCount;      // 0x08
};

struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Owner_140B97840
{
    void Queue(const Key_140B97840& tKey, const TextView_140B97840& tText);   // 0x0000000140B97840
};

// Posts a kind-10 message about the object to the queue at +0x50BAC0 of the returned context, when it holds anything.
// 0x00000001401F1DB0
void sub_00000001401F1DB0(TextView_140B97840* pObject)
{
    if (pObject->nCount > 0)
    {
        Key_140B97840 tMessage;
        tMessage.nKind = 10;
        ((Owner_140B97840*)((char*)((Manager*)sub_0000000140B8B7B0()) + 0x50B810))->Queue(*(const Key_140B97840*)(&tMessage), *(const TextView_140B97840*)pObject);
    }
}
