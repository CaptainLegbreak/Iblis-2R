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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    char aBuffer[16];

    String_1400357E0()
    {
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        nSize = 0;
        aBuffer[0] = 0;
    }
    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};

struct StringView_140B9B3B0
{
    const char* pText;
    unsigned long long nLength;
};
void sub_0000000140B9B3B0(void* pFirst, void* pSecond, const StringView_140B9B3B0& tText, int nFourth, void* pFifth, void* pSixth, void* pSeventh);   // 0x0000000140B9B3B0
// iblis: differs this caller passes the type id as the fourth argument
bool sub_0000000140BE68D0(void* pFirst, void* pSecond, String_1400357E0* pOut);   // 0x0000000140BE68D0
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Descriptor_140BE75E0
{
    char pad00[0x18];
    int nTypeId;                            // 0x18
};
struct Message
{
    char pad00[0x18];
    Descriptor_140BE75E0* pDescriptor;      // 0x18
};
struct Message_141D207F8
{
    static Message* default_instance_;   // 0x0000000141D207F8
};

// Serializes a message into a string and, when that works, sends it with its type id through the client.
// 0x0000000140BE75E0
void sub_0000000140BE75E0(void* pFirst, void* pSecond, void** ppTarget, Message* pMessage, const StringView_140B9B3B0& tText, void* pContext)
{
    String_1400357E0 tData;
    if (pMessage && sub_0000000140BE68D0(pFirst, pSecond, &tData))
    {
        Registry_140B8B7B0* pRegistry = sub_0000000140B8B7B0();
        void* pTarget = *ppTarget;
        Descriptor_140BE75E0* pDescriptor = pMessage->pDescriptor;
        if (!pDescriptor)
            pDescriptor = Message_141D207F8::default_instance_->pDescriptor;
        sub_0000000140B9B3B0((char*)pRegistry + 0x50BAC0, &tData, tText, pDescriptor->nTypeId, pTarget, 0, pContext);
    }
}
