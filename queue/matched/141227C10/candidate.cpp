// Registers the methods of bgs.protocol.account.v1.AccountService on a channel.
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

struct Service_141227C10
{
    unsigned int nHash;                     // 0x00
    String_14007A040 tName;                 // 0x08
    Map_1411ECD80 tMethods;                 // 0x30

    template <unsigned long long N>
    __forceinline Service_141227C10(unsigned int hash, const char (&aText)[N])
    {
        nHash = hash;
        Param2_1400648B0 tLength = { aText[0] ? N - 1 : 0 };
        sub_00000001400648B0((String_1400357E0*)&tName, aText, tLength);
    }
};

struct EventSink_141227C10
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_141227C10& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_141227C10& tService);
};
struct EventSinkHolder { EventSink_141227C10* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern const char g_0000000141704D68[39];   // 0x0000000141704D68

// 0x0000000141227C10
void sub_0000000141227C10(unsigned int nChannel)
{
    Service_141227C10 tService(0x62DA0891, g_0000000141704D68);
    tService.tMethods.Reserve(12);
    tService.tMethods.Set(13, Value_1411ECD80("ResolveAccount", 14, 0x62DA08910000000Dull, 0));
    tService.tMethods.Set(25, Value_1411ECD80("Subscribe", 9, 0x62DA089100000019ull, 0));
    tService.tMethods.Set(26, Value_1411ECD80("Unsubscribe", 11, 0x62DA08910000001Aull, 0));
    tService.tMethods.Set(30, Value_1411ECD80("GetAccountState", 15, 0x62DA08910000001Eull, 0));
    tService.tMethods.Set(31, Value_1411ECD80("GetGameAccountState", 19, 0x62DA08910000001Full, 0));
    tService.tMethods.Set(32, Value_1411ECD80("GetLicenses", 11, 0x62DA089100000020ull, 0));
    tService.tMethods.Set(33, Value_1411ECD80("GetGameTimeRemainingInfo", 24, 0x62DA089100000021ull, 0));
    tService.tMethods.Set(35, Value_1411ECD80("GetCAISInfo", 11, 0x62DA089100000023ull, 0));
    tService.tMethods.Set(37, Value_1411ECD80("GetAuthorizedData", 17, 0x62DA089100000025ull, 0));
    tService.tMethods.Set(44, Value_1411ECD80("GetSignedAccountState", 21, 0x62DA08910000002Cull, 0));
    tService.tMethods.Set(45, Value_1411ECD80("GetAccountInfo", 14, 0x62DA08910000002Dull, 0));
    tService.tMethods.Set(46, Value_1411ECD80("GetAccountPlatformRestrictions", 30, 0x62DA08910000002Eull, 0));
    g_0000000141DCD1E8.pSink->AddService(nChannel, 0x62DA0891, tService);
}
