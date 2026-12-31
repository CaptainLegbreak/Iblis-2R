// Registers the methods of bgs.protocol.channel.v2.ChannelService on a channel.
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

struct String_1400357E0
{
    char* pData;                            // 0x00
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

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
pData = aBuffer; nCapacity = 15; bLocal = 1; nSize = 0; pData[0] = 0;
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

struct Service_14122CA70
{
    unsigned int nHash;                     // 0x00
    String_14007A040 tName;                 // 0x08
    Map_1411ECD80 tMethods;                 // 0x30

    template <unsigned long long N>
    __forceinline Service_14122CA70(unsigned int hash, const char (&aText)[N])
    {
        nHash = hash;
        reinterpret_cast<String_1400357E0*>(&tName)->assign(aText, aText[0] ? N - 1 : 0);
    }
};

struct EventSink_14122CA70
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_14122CA70& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_14122CA70& tService);
};
struct EventSinkHolder { EventSink_14122CA70* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern const char g_0000000141705EB8[39];   // 0x0000000141705EB8

// 0x000000014122CA70
void sub_000000014122CA70(unsigned int nChannel)
{
    Service_14122CA70 tService(0x798D39D1, g_0000000141705EB8);
    tService.tMethods.Reserve(23);
    tService.tMethods.Set(2, Value_1411ECD80("CreateChannel", 13, 0x798D39D100000002ull, 0));
    tService.tMethods.Set(3, Value_1411ECD80("DissolveChannel", 15, 0x798D39D100000003ull, 0));
    tService.tMethods.Set(4, Value_1411ECD80("GetChannel", 10, 0x798D39D100000004ull, 0));
    tService.tMethods.Set(5, Value_1411ECD80("GetPublicChannelTypes", 21, 0x798D39D100000005ull, 0));
    tService.tMethods.Set(6, Value_1411ECD80("FindChannel", 11, 0x798D39D100000006ull, 0));
    tService.tMethods.Set(10, Value_1411ECD80("Subscribe", 9, 0x798D39D10000000Aull, 0));
    tService.tMethods.Set(11, Value_1411ECD80("Unsubscribe", 11, 0x798D39D10000000Bull, 0));
    tService.tMethods.Set(21, Value_1411ECD80("SetAttribute", 12, 0x798D39D100000015ull, 0));
    tService.tMethods.Set(22, Value_1411ECD80("SetPrivacyLevel", 15, 0x798D39D100000016ull, 0));
    tService.tMethods.Set(23, Value_1411ECD80("SendMessage", 11, 0x798D39D100000017ull, 0));
    tService.tMethods.Set(24, Value_1411ECD80("SetTypingIndicator", 18, 0x798D39D100000018ull, 0));
    tService.tMethods.Set(30, Value_1411ECD80("Join", 4, 0x798D39D10000001Eull, 0));
    tService.tMethods.Set(31, Value_1411ECD80("Leave", 5, 0x798D39D10000001Full, 0));
    tService.tMethods.Set(32, Value_1411ECD80("Kick", 4, 0x798D39D100000020ull, 0));
    tService.tMethods.Set(40, Value_1411ECD80("SetMemberAttribute", 18, 0x798D39D100000028ull, 0));
    tService.tMethods.Set(41, Value_1411ECD80("AssignRole", 10, 0x798D39D100000029ull, 0));
    tService.tMethods.Set(42, Value_1411ECD80("UnassignRole", 12, 0x798D39D10000002Aull, 0));
    tService.tMethods.Set(50, Value_1411ECD80("SendInvitation", 14, 0x798D39D100000032ull, 0));
    tService.tMethods.Set(51, Value_1411ECD80("AcceptInvitation", 16, 0x798D39D100000033ull, 0));
    tService.tMethods.Set(52, Value_1411ECD80("DeclineInvitation", 17, 0x798D39D100000034ull, 0));
    tService.tMethods.Set(53, Value_1411ECD80("RevokeInvitation", 16, 0x798D39D100000035ull, 0));
    tService.tMethods.Set(60, Value_1411ECD80("SendSuggestion", 14, 0x798D39D10000003Cull, 0));
    tService.tMethods.Set(70, Value_1411ECD80("GetJoinVoiceToken", 17, 0x798D39D100000046ull, 0));
    g_0000000141DCD1E8.pSink->AddService(nChannel, 0x798D39D1, tService);
}
