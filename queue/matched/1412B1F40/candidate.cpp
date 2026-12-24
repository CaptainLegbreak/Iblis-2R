// iblis: std:c++17
#include <stddef.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct PayloadInfo_14007E0E0
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14007E0E0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007E0E0* pInfo) const;
    virtual void Unknown18();
    virtual void CopyTo(void* pWhere) const;
};

// Holds one type-erased object: bit 0 set means the slot holds a heap pointer, clear means the object lives in the
// slot itself; 1 alone is empty.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);

    const IPayload_14007E0E0* Get() const
    {
        return (*(const unsigned char*)&nValue & 1) ? (const IPayload_14007E0E0*)(nValue & ~1ull) : (const IPayload_14007E0E0*)this;
    }
};

__forceinline Payload_1412F4B00::Payload_1412F4B00(const Payload_1412F4B00& other)
{
    nValue = 1;
    const IPayload_14007E0E0* pObject = other.Get();
    if (pObject)
    {
        PayloadInfo_14007E0E0 tInfo;
        pObject->GetInfo(&tInfo);
        size_t nSize = tInfo.nSize;
        void* pWhere;
        if (tInfo.bInline && nSize <= sizeof(Payload_1412F4B00) && tInfo.nAlign <= 8)
        {
            pWhere = this;
        }
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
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
struct Slot_1412B2100
{
    unsigned long long nTag;
    unsigned long long aValue[4];

    Slot_1412B2100()
    {
        At(aValue, 0) = 0;
        aValue[1] = 0;
        aValue[2] = 0;
        aValue[3] = 0;
        nTag = 1;
    }
};

struct String_1412B2100
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1412B2100(const char* pText, unsigned long long nLength);
    String_1412B2100()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        pData[0] = 0;
    }
};

struct HashTable_1412B2100
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    HashTable_1412B2100()
    {
        nBuckets = 8;
        nCount = 0;
        pBuckets = 0;
        fMaxLoad = 1.0f;
    }
};

struct Optional_1412B2100
{
    union
    {
        char nDummy;
        int nValue;
    };
    bool bHasValue;

    Optional_1412B2100() : bHasValue(false) {}
};

struct Settings_1412B2100
{
    Slot_1412B2100 tSlot0;                  // 0x000
    Slot_1412B2100 tSlot1;                  // 0x028
    Slot_1412B2100 tSlot2;                  // 0x050
    Slot_1412B2100 tSlot3;                  // 0x078
    String_1412B2100 tName;                 // 0x0A0
    HashTable_1412B2100 tTable;             // 0x0C8
    void* pE8;                              // 0x0E8
    void* pF0;                              // 0x0F0
    HashTable_1412B2100 tTable2;            // 0x0F8
    bool bFlag118;                          // 0x118
    bool bFlag119;                          // 0x119
    bool bFlag11A;                          // 0x11A
    String_1412B2100 tString120;            // 0x120
    String_1412B2100 tString148;            // 0x148
    String_1412B2100 tString170;            // 0x170
    bool bFlag198;                          // 0x198
    int n19C;                               // 0x19C
    Optional_1412B2100 tOptional1A0;        // 0x1A0
    Optional_1412B2100 tOptional1A8;        // 0x1A8

    Settings_1412B2100();   // 0x00000001412B2100
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1412B2100::String_1412B2100(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// libcurl.
struct Curl_easy;
static unsigned int g_0000000141E37238;   // 0x0000000141E37238
// The rest of libcurl counts its users there.
void SetInitialized(unsigned int n) { g_0000000141E37238 = n; }
int sub_0000000140AFC130(long nFlags, bool bMemoryFunctions);   // 0x0000000140AFC130
// iblis: differs libcurl's global_init(flags, memory functions) returns its error code, tested here; the flags are never read
int sub_0000000140B0BFC0(Curl_easy** ppData);   // 0x0000000140B0BFC0
__forceinline Curl_easy* curl_easy_init()
{
    if (!g_0000000141E37238)
    {
        const int nResult = sub_0000000140AFC130(3, true);
        if (nResult)
            return nullptr;
    }
    Curl_easy* pData;
    const int nResult = sub_0000000140B0BFC0(&pData);
    if (nResult)
        return nullptr;
    return pData;
}
struct Request
{
    void* pOwner;                           // 0x000
    String_1412B2100 tUrl;                  // 0x008
    Settings_1412B2100 tSettings;           // 0x030
    void* p1E0;                             // 0x1E0
    Curl_easy* pCurl;                       // 0x1E8
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
    void* p200;                             // 0x200
    String_1412B2100 tError;                // 0x208
    HashTable_1412B2100 tHeaders;           // 0x230
    int n250;                               // 0x250
    int n254;                               // 0x254
    Payload_1412F4B00 tDone;                // 0x258
    Slot_1412B2100 tProgress;               // 0x280

    Request(void* pFrom, const StringView& tFrom, const Payload_1412F4B00& tCallback);
};

// A request to an address, which calls back when it is done.
// 0x00000001412B1F40
Request::Request(void* pFrom, const StringView& tFrom, const Payload_1412F4B00& tCallback)
    : pOwner(pFrom), tUrl(tFrom.pData, tFrom.nSize), p1E0(nullptr), pCurl(curl_easy_init()), p1F0(nullptr), p1F8(nullptr), p200(nullptr), n250(0), n254(8), tDone(tCallback)
{
}
