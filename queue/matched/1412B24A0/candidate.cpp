// Registers the methods of bgs.protocol.channel.v2.ChannelListener on a channel.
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
nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0;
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

struct Service_1412B24A0
{
    unsigned int nHash;                     // 0x00
    String_140088E90 tName;                 // 0x08
    Map_141271720 tMethods;                 // 0x30

    __forceinline Service_1412B24A0() {}
};

struct EventSink_1412B24A0
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_1412B24A0& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_1412B24A0& tService);
};
struct EventSinkHolder { EventSink_1412B24A0* pSink; };
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern const char g_00000001417F35C8[40];   // 0x00000001417F35C8

// 0x00000001412B24A0
void sub_00000001412B24A0(unsigned int nChannel)
{
    Service_1412B24A0 tService;
    tService.nHash = 0x1AE52686;
    Param2_140069E00 tLength = { g_00000001417F35C8[0] ? sizeof(g_00000001417F35C8) - 1 : 0 };
    sub_0000000140069E00((String_140035890*)&tService.tName, g_00000001417F35C8, tLength);
    tService.tMethods.Reserve(11);
    tService.tMethods.Set(3, Value_141271720("OnMemberAdded", 13, 0x1AE5268680000003ull, 1));
    tService.tMethods.Set(4, Value_141271720("OnMemberRemoved", 15, 0x1AE5268680000004ull, 1));
    tService.tMethods.Set(5, Value_141271720("OnMemberAttributeChanged", 24, 0x1AE5268680000005ull, 1));
    tService.tMethods.Set(6, Value_141271720("OnMemberRoleChanged", 19, 0x1AE5268680000006ull, 1));
    tService.tMethods.Set(10, Value_141271720("OnSendMessage", 13, 0x1AE526868000000Aull, 1));
    tService.tMethods.Set(11, Value_141271720("OnTypingIndicator", 17, 0x1AE526868000000Bull, 1));
    tService.tMethods.Set(16, Value_141271720("OnAttributeChanged", 18, 0x1AE5268680000010ull, 1));
    tService.tMethods.Set(17, Value_141271720("OnPrivacyLevelChanged", 21, 0x1AE5268680000011ull, 1));
    tService.tMethods.Set(18, Value_141271720("OnInvitationAdded", 17, 0x1AE5268680000012ull, 1));
    tService.tMethods.Set(19, Value_141271720("OnInvitationRemoved", 19, 0x1AE5268680000013ull, 1));
    tService.tMethods.Set(20, Value_141271720("OnSuggestionAdded", 17, 0x1AE5268680000014ull, 1));
    g_0000000141EBC5B8.pSink->AddListener(nChannel, 0x1AE52686, tService);
}
