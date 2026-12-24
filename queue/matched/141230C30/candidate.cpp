// Registers the methods of bgs.protocol.friends.v2.client.FriendsListener on a channel.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct UIntHashNode_14007C1C0;
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_0000000140086C30(UIntHashTable_14007C1C0* pMap, unsigned long long nRequested);   // 0x0000000140086C30
struct Map_140B8F7D0;
void sub_0000000140B8F7D0(Map_140B8F7D0* pMap);   // 0x0000000140B8F7D0

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0

// A string with a 15-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_14007A040()
    {
nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0;
    }
    __forceinline String_14007A040(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline ~String_14007A040()
    {
        if (!bLocal)
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// One method of a service: its name, the service's hash with the method's number, and options.
struct Value_1411ECD80
{
    String_14007A040 tName;                 // 0x00
    unsigned long long nId;                 // 0x28
    int nOptions;                           // 0x30

    __forceinline Value_1411ECD80(const char* pText, unsigned long long nLength, unsigned long long id, int options) : tName(pText, nLength), nId(id), nOptions(options) {}
};

struct Map_1411ECD80 : UIntHashTable_14007C1C0
{
    __forceinline Map_1411ECD80()
    {
nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f;
    }
    __forceinline ~Map_1411ECD80() { sub_0000000140B8F7D0((Map_140B8F7D0*)this); }
    __forceinline void Reserve(unsigned long long nCount) { sub_0000000140086C30(this, (unsigned long long)((float)nCount / fMaxLoadFactor + 0.5f)); }
    Value_1411ECD80& sub_00000001411ECD80(const unsigned int& nKey);   // 0x00000001411ECD80
    __forceinline void Set(unsigned int nKey, Value_1411ECD80&& tMethod)
    {
        Value_1411ECD80& tSlot = sub_00000001411ECD80(nKey);
        tSlot.tName.MoveFrom(tMethod.tName);
        tSlot.nId = tMethod.nId;
        tSlot.nOptions = tMethod.nOptions;
    }
};

struct Service_141230C30
{
    unsigned int nHash;                     // 0x00
    String_14007A040 tName;                 // 0x08
    Map_1411ECD80 tMethods;                 // 0x30

    __forceinline Service_141230C30() {}
};

struct EventSink_141230C30
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_141230C30& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_141230C30& tService);
};
struct EventSinkHolder { EventSink_141230C30* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern const char g_0000000141706490[47];   // 0x0000000141706490

// 0x0000000141230C30
void sub_0000000141230C30(unsigned int nChannel)
{
    Service_141230C30 tService;
    tService.nHash = 0xDBC01A89;
    Param2_1400648B0 tLength = { g_0000000141706490[0] ? sizeof(g_0000000141706490) - 1 : 0 };
    sub_00000001400648B0((String_1400357E0*)&tService.tName, g_0000000141706490, tLength);
    tService.tMethods.Reserve(7);
    tService.tMethods.Set(1, Value_1411ECD80("OnFriendAdded", 13, 0xDBC01A89C0000001ull, 1));
    tService.tMethods.Set(2, Value_1411ECD80("OnFriendRemoved", 15, 0xDBC01A89C0000002ull, 1));
    tService.tMethods.Set(3, Value_1411ECD80("OnReceivedInvitationAdded", 25, 0xDBC01A89C0000003ull, 1));
    tService.tMethods.Set(4, Value_1411ECD80("OnReceivedInvitationRemoved", 27, 0xDBC01A89C0000004ull, 1));
    tService.tMethods.Set(5, Value_1411ECD80("OnSentInvitationAdded", 21, 0xDBC01A89C0000005ull, 1));
    tService.tMethods.Set(6, Value_1411ECD80("OnSentInvitationRemoved", 23, 0xDBC01A89C0000006ull, 1));
    tService.tMethods.Set(7, Value_1411ECD80("OnUpdateFriendState", 19, 0xDBC01A89C0000007ull, 1));
    g_0000000141DCD1E8.pSink->AddListener(nChannel, 0xDBC01A89, tService);
}
