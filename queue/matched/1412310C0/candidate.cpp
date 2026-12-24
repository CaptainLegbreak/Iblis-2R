// Registers the methods of bgs.protocol.friends.v2.client.FriendsService on a channel.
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

struct Service_1412310C0
{
    unsigned int nHash;                     // 0x00
    String_14007A040 tName;                 // 0x08
    Map_1411ECD80 tMethods;                 // 0x30

    template <unsigned long long N>
    __forceinline Service_1412310C0(unsigned int hash, const char (&aText)[N])
    {
        nHash = hash;
        Param2_1400648B0 tLength = { aText[0] ? N - 1 : 0 };
        sub_00000001400648B0((String_1400357E0*)&tName, aText, tLength);
    }
};

struct EventSink_1412310C0
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_1412310C0& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_1412310C0& tService);
};
struct EventSinkHolder { EventSink_1412310C0* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern const char g_0000000141706558[46];   // 0x0000000141706558

// 0x00000001412310C0
void sub_00000001412310C0(unsigned int nChannel)
{
    Service_1412310C0 tService(0x5869BE8C, g_0000000141706558);
    tService.tMethods.Reserve(14);
    tService.tMethods.Set(1, Value_1411ECD80("Subscribe", 9, 0x5869BE8C40000001ull, 0));
    tService.tMethods.Set(2, Value_1411ECD80("Unsubscribe", 11, 0x5869BE8C40000002ull, 0));
    tService.tMethods.Set(3, Value_1411ECD80("GetSentInvitations", 18, 0x5869BE8C40000003ull, 0));
    tService.tMethods.Set(4, Value_1411ECD80("GetReceivedInvitations", 22, 0x5869BE8C40000004ull, 0));
    tService.tMethods.Set(5, Value_1411ECD80("GetFriends", 10, 0x5869BE8C40000005ull, 0));
    tService.tMethods.Set(6, Value_1411ECD80("IsFriend", 8, 0x5869BE8C40000006ull, 0));
    tService.tMethods.Set(7, Value_1411ECD80("ViewFriends", 11, 0x5869BE8C40000007ull, 0));
    tService.tMethods.Set(8, Value_1411ECD80("SendInvitation", 14, 0x5869BE8C40000008ull, 0));
    tService.tMethods.Set(9, Value_1411ECD80("AcceptInvitation", 16, 0x5869BE8C40000009ull, 0));
    tService.tMethods.Set(10, Value_1411ECD80("RevokeInvitation", 16, 0x5869BE8C4000000Aull, 0));
    tService.tMethods.Set(11, Value_1411ECD80("RevokeAllInvitations", 20, 0x5869BE8C4000000Bull, 0));
    tService.tMethods.Set(12, Value_1411ECD80("IgnoreInvitation", 16, 0x5869BE8C4000000Cull, 0));
    tService.tMethods.Set(13, Value_1411ECD80("RemoveFriend", 12, 0x5869BE8C4000000Dull, 0));
    tService.tMethods.Set(14, Value_1411ECD80("UpdateFriendState", 17, 0x5869BE8C4000000Eull, 0));
    g_0000000141DCD1E8.pSink->AddService(nChannel, 0x5869BE8C, tService);
}
