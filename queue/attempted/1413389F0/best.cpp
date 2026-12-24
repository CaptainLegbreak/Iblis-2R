// iblis: std:c++17
#include <stddef.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct PayloadInfo_14008D6F0
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14008D6F0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008D6F0* pInfo) const;
    virtual void Unknown18();
    virtual void CopyTo(void* pWhere) const;
};

// Holds one type-erased object: bit 0 set means the slot holds a heap pointer, clear means the object lives in the
// slot itself; 1 alone is empty.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);

    const IPayload_14008D6F0* Get() const
    {
        return (*(const unsigned char*)&nValue & 1) ? (const IPayload_14008D6F0*)(nValue & ~1ull) : (const IPayload_14008D6F0*)this;
    }
};

__forceinline Payload_1413832F0::Payload_1413832F0(const Payload_1413832F0& other)
{
    nValue = 1;
    const IPayload_14008D6F0* pObject = other.Get();
    if (pObject)
    {
        PayloadInfo_14008D6F0 tInfo;
        pObject->GetInfo(&tInfo);
        size_t nSize = tInfo.nSize;
        void* pWhere;
        if (tInfo.bInline && nSize <= sizeof(Payload_1413832F0) && tInfo.nAlign <= 8)
        {
            pWhere = this;
        }
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pWhere = pAllocator->Allocate(nSize, 16);
        }
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        pObject->CopyTo(pWhere);
    }
}
// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; ArrayView<T> tView_2 = tView;
const ArrayView<T>& rView = tView_2; return rView[(long long)nIndex]; }
struct Slot_141338BB0
{
    unsigned long long nTag;
    unsigned long long aValue[4];

    Slot_141338BB0()
    {
        At(aValue, 0) = 0;
        aValue[1] = 0;
        aValue[2] = 0;
        aValue[3] = 0;
        nTag = 1;
    }
};

struct String_141338BB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_141338BB0(const char* pText, unsigned long long nLength);
    String_141338BB0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        pData[0] = 0;
    }
};

struct HashTable_141338BB0
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    HashTable_141338BB0()
    {
        nBuckets = 8;
        nCount = 0;
        pBuckets = 0;
        fMaxLoad = 1.0f;
    }
};

struct Optional_141338BB0
{
    union
    {
        char nDummy;
        int nValue;
    };
    bool bHasValue;

    Optional_141338BB0() : bHasValue(false) {}
};

struct Settings_141338BB0
{
    Slot_141338BB0 tSlot0;                  // 0x000
    Slot_141338BB0 tSlot1;                  // 0x028
    Slot_141338BB0 tSlot2;                  // 0x050
    Slot_141338BB0 tSlot3;                  // 0x078
    String_141338BB0 tName;                 // 0x0A0
    HashTable_141338BB0 tTable;             // 0x0C8
    void* pE8;                              // 0x0E8
    void* pF0;                              // 0x0F0
    HashTable_141338BB0 tTable2;            // 0x0F8
    bool bFlag118;                          // 0x118
    bool bFlag119;                          // 0x119
    bool bFlag11A;                          // 0x11A
    String_141338BB0 tString120;            // 0x120
    String_141338BB0 tString148;            // 0x148
    String_141338BB0 tString170;            // 0x170
    bool bFlag198;                          // 0x198
    int n19C;                               // 0x19C
    Optional_141338BB0 tOptional1A0;        // 0x1A0
    Optional_141338BB0 tOptional1A8;        // 0x1A8

    Settings_141338BB0();   // 0x0000000141338BB0
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__forceinline String_141338BB0::String_141338BB0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// libcurl.
struct Curl_easy;
static unsigned int g_0000000141F264A8;   // 0x0000000141F264A8
// The rest of libcurl counts its users there.
void SetInitialized(unsigned int n) { g_0000000141F264A8 = n; }
int sub_0000000140B760A0(long nFlags, bool bMemoryFunctions);   // 0x0000000140B760A0
// iblis: differs libcurl's global_init(flags, memory functions) returns its error code, tested here; the flags are never read
int sub_0000000140B85F30(Curl_easy** ppData);   // 0x0000000140B85F30
__forceinline Curl_easy* curl_easy_init()
{
    if (!g_0000000141F264A8)
    {
        const int nResult = sub_0000000140B760A0(3, true);
        if (nResult)
            return nullptr;
    }
    Curl_easy* pData;
    const int nResult = sub_0000000140B85F30(&pData);
    if (nResult)
        return nullptr;
    return pData;
}
struct Request
{
    void* pOwner;                           // 0x000
    String_141338BB0 tUrl;                  // 0x008
    Settings_141338BB0 tSettings;           // 0x030
    void* p1E0;                             // 0x1E0
    Curl_easy* pCurl;                       // 0x1E8
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
    void* p200;                             // 0x200
    String_141338BB0 tError;                // 0x208
    HashTable_141338BB0 tHeaders;           // 0x230
    int n250;                               // 0x250
    int n254;                               // 0x254
    Payload_1413832F0 tDone;                // 0x258
    Slot_141338BB0 tProgress;               // 0x280

    Request(void* pFrom, const StringView& tFrom, const Payload_1413832F0& tCallback);
};

// A request to an address, which calls back when it is done.
// 0x00000001413389F0
Request::Request(void* pFrom, const StringView& tFrom, const Payload_1413832F0& tCallback)
    : pOwner(pFrom), tUrl(tFrom.pData, tFrom.nSize), p1E0(nullptr), pCurl(curl_easy_init()), p1F0(nullptr), p1F8(nullptr), p200(nullptr), n250(0), n254(8), tDone(tCallback)
{
}
