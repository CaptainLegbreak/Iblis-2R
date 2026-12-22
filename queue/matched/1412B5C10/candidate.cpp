// Registers the methods of bgs.protocol.friends.v2.client.FriendsService on a channel.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct UIntHashNode_14008B260;
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_0000000140097280(UIntHashTable_14008B260* pMap, unsigned long long nRequested);   // 0x0000000140097280
struct Map_140C0A4A0;
void sub_0000000140C0A4A0(Map_140C0A4A0* pMap);   // 0x0000000140C0A4A0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

// A string with a 15-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140088E90()
    {
pData = aBuffer; nCapacity = 15; bLocal = 1; nSize = 0; pData[0] = 0;
    }
    __forceinline String_140088E90(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline ~String_140088E90()
    {
        if (!bLocal)
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// One method of a service: its name, the service's hash with the method's number, and options.
struct Value_141271720
{
    String_140088E90 tName;                 // 0x00
    unsigned long long nId;                 // 0x28
    int nOptions;                           // 0x30

    __forceinline Value_141271720(const char* pText, unsigned long long nLength, unsigned long long id, int options) : tName(pText, nLength), nId(id), nOptions(options) {}
};

struct Map_141271720 : UIntHashTable_14008B260
{
    __forceinline Map_141271720()
    {
nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f;
    }
    __forceinline ~Map_141271720() { sub_0000000140C0A4A0((Map_140C0A4A0*)this); }
    __forceinline void Reserve(unsigned long long nCount) { sub_0000000140097280(this, (unsigned long long)((float)nCount / fMaxLoadFactor + 0.5f)); }
    Value_141271720& sub_0000000141271720(const unsigned int& nKey);   // 0x0000000141271720
    __forceinline void Set(unsigned int nKey, Value_141271720&& tMethod)
    {
        Value_141271720& tSlot = sub_0000000141271720(nKey);
        tSlot.tName.MoveFrom(tMethod.tName);
        tSlot.nId = tMethod.nId;
        tSlot.nOptions = tMethod.nOptions;
    }
};

struct Service_1412B5C10
{
    unsigned int nHash;                     // 0x00
    String_140088E90 tName;                 // 0x08
    Map_141271720 tMethods;                 // 0x30

    template <unsigned long long N>
    __forceinline Service_1412B5C10(unsigned int hash, const char (&aText)[N])
    {
        nHash = hash;
        Param2_140069E00 tLength = { aText[0] ? N - 1 : 0 };
        sub_0000000140069E00((String_140035890*)&tName, aText, tLength);
    }
};

struct EventSink_1412B5C10
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_1412B5C10& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_1412B5C10& tService);
};
struct EventSinkHolder { EventSink_1412B5C10* pSink; };
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern const char g_00000001417F3B70[46];   // 0x00000001417F3B70

// 0x00000001412B5C10
void sub_00000001412B5C10(unsigned int nChannel)
{
    Service_1412B5C10 tService(0x5869BE8C, g_00000001417F3B70);
    tService.tMethods.Reserve(14);
    tService.tMethods.Set(1, Value_141271720("Subscribe", 9, 0x5869BE8C40000001ull, 0));
    tService.tMethods.Set(2, Value_141271720("Unsubscribe", 11, 0x5869BE8C40000002ull, 0));
    tService.tMethods.Set(3, Value_141271720("GetSentInvitations", 18, 0x5869BE8C40000003ull, 0));
    tService.tMethods.Set(4, Value_141271720("GetReceivedInvitations", 22, 0x5869BE8C40000004ull, 0));
    tService.tMethods.Set(5, Value_141271720("GetFriends", 10, 0x5869BE8C40000005ull, 0));
    tService.tMethods.Set(6, Value_141271720("IsFriend", 8, 0x5869BE8C40000006ull, 0));
    tService.tMethods.Set(7, Value_141271720("ViewFriends", 11, 0x5869BE8C40000007ull, 0));
    tService.tMethods.Set(8, Value_141271720("SendInvitation", 14, 0x5869BE8C40000008ull, 0));
    tService.tMethods.Set(9, Value_141271720("AcceptInvitation", 16, 0x5869BE8C40000009ull, 0));
    tService.tMethods.Set(10, Value_141271720("RevokeInvitation", 16, 0x5869BE8C4000000Aull, 0));
    tService.tMethods.Set(11, Value_141271720("RevokeAllInvitations", 20, 0x5869BE8C4000000Bull, 0));
    tService.tMethods.Set(12, Value_141271720("IgnoreInvitation", 16, 0x5869BE8C4000000Cull, 0));
    tService.tMethods.Set(13, Value_141271720("RemoveFriend", 12, 0x5869BE8C4000000Dull, 0));
    tService.tMethods.Set(14, Value_141271720("UpdateFriendState", 17, 0x5869BE8C4000000Eull, 0));
    g_0000000141EBC5B8.pSink->AddService(nChannel, 0x5869BE8C, tService);
}
