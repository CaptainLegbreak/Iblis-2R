struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    char aBuffer[16];

    String_140035890()
    {
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        nSize = 0;
        aBuffer[0] = 0;
    }
    ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};

struct StringView_140C16070
{
    const char* pText;
    unsigned long long nLength;
};
void sub_0000000140C16070(void* pFirst, void* pSecond, const StringView_140C16070& tText, int nFourth, void* pFifth, void* pSixth, void* pSeventh);   // 0x0000000140C16070
// iblis: differs this caller passes the type id as the fourth argument
bool sub_0000000140C61CE0(void* pFirst, void* pSecond, String_140035890* pOut);   // 0x0000000140C61CE0
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Descriptor_140C629F0
{
    char pad00[0x18];
    int nTypeId;                            // 0x18
};
struct Message
{
    char pad00[0x18];
    Descriptor_140C629F0* pDescriptor;      // 0x18
};
struct Message_141E0F9B0
{
    static Message* default_instance_;   // 0x0000000141E0F9B0
};

// Serializes a message into a string and, when that works, sends it with its type id through the client.
// 0x0000000140C629F0
void sub_0000000140C629F0(void* pFirst, void* pSecond, void** ppTarget, Message* pMessage, const StringView_140C16070& tText, void* pContext)
{
    String_140035890 tData;
    if (pMessage && sub_0000000140C61CE0(pFirst, pSecond, &tData))
    {
        Registry_140C062C0* pRegistry = sub_0000000140C062C0();
        void* pTarget = *ppTarget;
        Descriptor_140C629F0* pDescriptor = pMessage->pDescriptor;
        if (!pDescriptor)
            pDescriptor = Message_141E0F9B0::default_instance_->pDescriptor;
        sub_0000000140C16070((char*)pRegistry + 0x50BAC0, &tData, tText, pDescriptor->nTypeId, pTarget, 0, pContext);
    }
}
