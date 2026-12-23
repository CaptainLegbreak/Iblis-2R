// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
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
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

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
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_Log();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141EBD620))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_Log() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141EBD570), 4, "", 0).Stream()

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Text_1413A0190& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
struct UnsignedStream;
UnsignedStream* sub_0000000141128F40(UnsignedStream* pStream, unsigned int nValue);   // 0x0000000141128F40
// iblis: differs it hands its stream on
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, unsigned int nValue)
{
    return *(sub_0000000140326C60_Stream*)sub_0000000141128F40((UnsignedStream*)&tStream, nValue);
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Message_14135A860;
bool sub_0000000140A7DEB0(const char* pData, int nSize, Message_14135A860* pMessage);   // 0x0000000140A7DEB0
extern Message_14135A860 g_0000000141D274B8;   // 0x0000000141D274B8  an empty message
// How a call went.
struct Status
{
    unsigned int nOrigin;                   // 0x00
    unsigned int nCode;                     // 0x04
    __forceinline Status(unsigned long long n) : nOrigin((unsigned int)(n >> 32)), nCode((unsigned int)n) {}
    __forceinline Status(unsigned int nFrom, unsigned int nWhat) : nOrigin(nFrom), nCode(nWhat) {}
};
struct ICallback_141357BD0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Status& tStatus, Message_14135A860& tMessage);
};
struct IPayload_1413832F0;
// Who waits for an answer; bit 0 of the first word: the callback is on the heap.
struct Payload_1413832F0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[32];                      // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
    __forceinline ICallback_141357BD0* Get() const { return tTagged.bHeap ? (ICallback_141357BD0*)(tTagged.nValue & ~1ull) : (ICallback_141357BD0*)this; }
    __forceinline void operator()(Status tStatus, Message_14135A860& tMessage) const { Get()->Invoke(tStatus, tMessage); }
    __forceinline ~Payload_1413832F0()
    {
        ICallback_141357BD0* const pCallback = Get();
        if (pCallback)
        {
            pCallback->Destroy(0);
            sub_000000014005F1C0(&tTagged);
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
    virtual Shared<Message_14135A860> Create();
};
struct CreateFunction
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline ICreate* Get() const { return (*(unsigned char*)&nValue & 1) ? (ICreate*)(nValue & ~1ull) : (ICreate*)this; }
    __forceinline Shared<Message_14135A860> operator()() const { return Get()->Create(); }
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
    Payload_1413832F0 tCallback;            // 0x10
};
struct Node_141357BD0
{
    Node_141357BD0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Request tRequest;                       // 0x10
};
struct Iterator_141357BD0
{
    Node_141357BD0* pNode;                  // 0x00
    Node_141357BD0** ppBucket;              // 0x08
    Node_141357BD0** ppEnd;                 // 0x10
};
struct Map_141357BD0
{
    unsigned long long nBuckets;            // 0x00
    Node_141357BD0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_141357BD0 Erase(const Iterator_141357BD0& tWhere);   // 0x0000000141357BD0
    __forceinline Iterator_141357BD0 End() const { return Iterator_141357BD0{ nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets }; }
    __forceinline Iterator_141357BD0 Find(unsigned long long nKey) const
    {
        if (ppBuckets)
        {
            Node_141357BD0** const ppBucket = &ppBuckets[HashOf(nKey) & (nBuckets - 1)];
            Node_141357BD0** ppNode = ppBucket;
            for (Node_141357BD0* pNode = *ppNode; pNode; pNode = *ppNode)
            {
                if (nKey == pNode->nKey)
                    break;
                ppNode = &pNode->pNext;
            }
            if (*ppNode)
                return Iterator_141357BD0{ *ppNode, ppBucket, ppBuckets + nBuckets };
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
    virtual void OnResponse(const Text_1413A0190& tTransport, unsigned int nRequest, unsigned long long nStatus);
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
    Map_141357BD0 tRequests;                // 0xB0

    void OnResponse(const Header& tHeader, const char* pData);
};

// Hands an answer to whoever made the call.
// 0x00000001413553B0
void RpcConnection::OnResponse(const Header& tHeader, const char* pData)
{
    pMeter->OnResponse(Text_1413A0190("ws", 2), tHeader.nRequest, tHeader.nStatus);
    const unsigned long long nMethod = (unsigned long long)tHeader.nService << 32 | tHeader.nMethod;
    Iterator_141357BD0 tWhere = tRequests.Find(tHeader.nRequest);
    if (tWhere.pNode)
    {
        pListener->OnResponse(tHeader.nService, tHeader.nMethod, tHeader.nRequest ^ (unsigned long long)this, tHeader.nSize, tHeader.nStatus == 0);
        const Request tRequest = tWhere.pNode->tRequest;
        tRequests.Erase(Iterator_141357BD0(tWhere));
        if (tHeader.nStatus != 0)
            OnFailure(tHeader);
        if (tRequest.tCallback.Get())
        {
            if (const Method* const pMethod = tMethods.Find(nMethod))
            {
                const Shared<Message_14135A860> tMessage = pMethod->tCreateResponse();
                if (pData)
                    sub_0000000140A7DEB0(pData, (int)tHeader.nSize, tMessage.pObject);
                tRequest.tCallback(Status(tHeader.nStatus), *tMessage.pObject);
            }
            else
                tRequest.tCallback(Status(6, 4), g_0000000141D274B8);
        }
    }
    else
        LOG_ERROR_Log << "Unmatched request id [" << tHeader.nRequest << "]. Dropping message.";
}
