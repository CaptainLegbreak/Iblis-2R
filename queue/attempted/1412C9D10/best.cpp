// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct Sink_Log
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_Log
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_Log* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_Log();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141DCE268))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_Log() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141DCE1A0), 4, "", 0).Stream()

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_141311330& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
struct UnsignedStream;
UnsignedStream* sub_00000001410A4810(UnsignedStream* pStream, unsigned int nValue);   // 0x00000001410A4810
// iblis: differs it hands its stream on
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, unsigned int nValue)
{
    return *(sub_00000001402DD770_Stream*)sub_00000001410A4810((UnsignedStream*)&tStream, nValue);
}
struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Message_1412D1720;
bool sub_0000000140A04120(const char* pData, int nSize, Message_1412D1720* pMessage);   // 0x0000000140A04120
extern Message_1412D1720 g_0000000141C38298;   // 0x0000000141C38298  an empty message
// How a call went.
struct Status
{
    unsigned int nOrigin;                   // 0x00
    unsigned int nCode;                     // 0x04
    __forceinline Status(unsigned long long n) : nOrigin((unsigned int)(n >> 32)), nCode((unsigned int)n) {}
    __forceinline Status(unsigned int nFrom, unsigned int nWhat) : nOrigin(nFrom), nCode(nWhat) {}
};
struct ICallback_1412CC5A0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Status& tStatus, Message_1412D1720& tMessage);
};
struct IPayload_1412F4B00;
// Who waits for an answer; bit 0 of the first word: the callback is on the heap.
struct Payload_1412F4B00
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[32];                      // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
    __forceinline ICallback_1412CC5A0* Get() const { return tTagged.bHeap ? (ICallback_1412CC5A0*)(tTagged.nValue & ~1ull) : (ICallback_1412CC5A0*)this; }
    __forceinline void operator()(Status tStatus, Message_1412D1720& tMessage) const { Get()->Invoke(tStatus, tMessage); }
    __forceinline ~Payload_1412F4B00()
    {
        ICallback_1412CC5A0* const pCallback = Get();
        if (pCallback)
        {
            pCallback->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline ~Shared()
    {
        if (pCounts)
            pCounts->Release();
    }
};
struct ICreate
{
    virtual void Destroy(int nFlags);
    virtual Shared<Message_1412D1720> Create();
};
struct CreateFunction
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline ICreate* Get() const { return (*(unsigned char*)&nValue & 1) ? (ICreate*)(nValue & ~1ull) : (ICreate*)this; }
    __forceinline Shared<Message_1412D1720> operator()() const { return Get()->Create(); }
};
__forceinline unsigned long long HashOf(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xFF51AFD7ED558CCDull;
    n ^= n >> 33;
    n *= 0xC4CEB9FE1A85EC53ull;
    n ^= n >> 33;
    return n;
}
// A call that has no answer yet.
struct Request
{
    unsigned int n00;                       // 0x00
    unsigned int n04;                       // 0x04
    unsigned int n08;                       // 0x08
    Payload_1412F4B00 tCallback;            // 0x10
};
struct Node_1412CC5A0
{
    Node_1412CC5A0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Request tRequest;                       // 0x10
};
struct Iterator_1412CC5A0
{
    Node_1412CC5A0* pNode;                  // 0x00
    Node_1412CC5A0** ppBucket;              // 0x08
    Node_1412CC5A0** ppEnd;                 // 0x10
};
struct Map_1412CC5A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1412CC5A0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_1412CC5A0 Erase(const Iterator_1412CC5A0& tWhere);   // 0x00000001412CC5A0
    __forceinline Iterator_1412CC5A0 End() const { return Iterator_1412CC5A0{ nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets }; }
    __forceinline Iterator_1412CC5A0 Find(unsigned long long nKey) const
    {
        if (ppBuckets)
        {
            Node_1412CC5A0** const ppBucket = &ppBuckets[HashOf(nKey) & (nBuckets - 1)];
            Node_1412CC5A0** ppNode = ppBucket;
            for (Node_1412CC5A0* pNode = *ppNode; pNode; pNode = *ppNode)
            {
                if (nKey == pNode->nKey)
                    break;
                ppNode = &pNode->pNext;
            }
            if (*ppNode)
                return Iterator_1412CC5A0{ *ppNode, ppBucket, ppBuckets + nBuckets };
        }
        return End();
    }
};
// What a method of a service can do.
struct Method
{
    Method* pNext;                          // 0x00
    unsigned long long nKey;                // 0x08
    char a10[0x108 - 0x10];
    CreateFunction tCreateResponse;         // 0x108
};
struct Methods
{
    unsigned long long nBuckets;            // 0x00
    Method** ppBuckets;                     // 0x08

    __forceinline Method* Find(unsigned long long nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Method** ppNode = &ppBuckets[HashOf(nKey) & (nBuckets - 1)];
        for (Method* pNode = *ppNode; pNode; pNode = *ppNode)
        {
            if (nKey == pNode->nKey)
                break;
            ppNode = &pNode->pNext;
        }
        return *ppNode;
    }
};
// The head of an answer.
struct Header
{
    char a00[0x38];
    unsigned int nService;                  // 0x38
    unsigned int nMethod;                   // 0x3C
    unsigned int nRequest;                  // 0x40
    unsigned long long nStatus;             // 0x48
    unsigned int nSize;                     // 0x50
};
struct IMeter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnResponse(const Text_141311330& tTransport, unsigned int nRequest, unsigned long long nStatus);
};
struct IListener
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnResponse(unsigned int nService, unsigned int nMethod, unsigned long long nId, unsigned long long nSize, bool bOk);
};
struct RpcConnection
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void OnFailure(const Header& tHeader);
    void* p08;                              // 0x08
    IMeter* pMeter;                         // 0x10
    IListener* pListener;                   // 0x18
    char a20[0x70 - 0x20];
    Methods tMethods;                       // 0x70
    char a80[0xB0 - 0x80];
    Map_1412CC5A0 tRequests;                // 0xB0

    void OnResponse(const Header& tHeader, const char* pData);
};

// Hands an answer to whoever made the call.
// 0x00000001412C9D10
void RpcConnection::OnResponse(const Header& tHeader, const char* pData)
{
    pMeter->OnResponse(Text_141311330("ws", 2), tHeader.nRequest, tHeader.nStatus);
    const unsigned long long nMethod = (unsigned long long)tHeader.nService << 32 | tHeader.nMethod;
    Iterator_1412CC5A0 tWhere = tRequests.Find(tHeader.nRequest);
    if (tWhere.pNode)
    {
        pListener->OnResponse(tHeader.nService, tHeader.nMethod, tHeader.nRequest ^ (unsigned long long)this, tHeader.nSize, tHeader.nStatus == 0);
        const Request tRequest = tWhere.pNode->tRequest;
        tRequests.Erase(Iterator_1412CC5A0(tWhere));
        if (tHeader.nStatus != 0)
            OnFailure(tHeader);
        if (tRequest.tCallback.Get())
        {
            if (const Method* const pMethod = tMethods.Find(nMethod))
            {
                const Shared<Message_1412D1720> tMessage = pMethod->tCreateResponse();
                if (pData)
                    sub_0000000140A04120(pData, (int)tHeader.nSize, tMessage.pObject);
                tRequest.tCallback(Status(tHeader.nStatus), *tMessage.pObject);
            }
            else
                tRequest.tCallback(Status(6, 4), g_0000000141C38298);
        }
    }
    else
        LOG_ERROR_Log << "Unmatched request id [" << tHeader.nRequest << "]. Dropping message.";
}
