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
struct Layout_1400781C0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};
// What a callable can do; the arguments go by reference.
template <class... A> struct IPayload
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(A... a);
    virtual void GetLayout(Layout_1400781C0* pLayout);
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere);
};
// A callable of up to 40 bytes in place, or a pointer to one on the heap (bit 0 of the first word).
template <class... A> struct Function
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline IPayload<A...>* Get() const { return (*(unsigned char*)&nValue & 1) ? (IPayload<A...>*)(nValue & ~1ull) : (IPayload<A...>*)this; }
    __forceinline void operator()(const A&... a) const { Get()->Invoke(a...); }
};
struct ProtoString_1413B9650;
extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240
#pragma intrinsic(memset)
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern void* g_0000000141810A58[];   // 0x0000000141810A58
struct Object_1414249A0
{
    ~Object_1414249A0();   // 0x0000000141424A00
};
// The protobuf message around a call that came in by UDP: which method of which service, and its own message.
struct UdpRequest
{
    void** pVtbl;                           // 0x00
    union { Text_1413A0190 _unknown_fields_; };   // 0x08  freed by the destructor below
    unsigned int _has_bits_[1];             // 0x30
    int _cached_size_;                      // 0x34
    unsigned int service_hash_;             // 0x38
    unsigned int method_id_;                // 0x3C
    String_140035890* payload_;             // 0x40

    __forceinline UdpRequest() : pVtbl(g_0000000141810A58), _unknown_fields_()
    {
        sub_0000000140713320();
        payload_ = (String_140035890*)g_0000000141DEAF58;
        memset(_has_bits_, 0, sizeof(_has_bits_));
        _cached_size_ = 0;
        service_hash_ = 0;
        method_id_ = 0;
    }
    __forceinline ~UdpRequest() { ((Object_1414249A0*)this)->~Object_1414249A0(); }
};
struct Message_14135A860;
bool sub_0000000140A7DEB0(const char* pData, int nSize, Message_14135A860* pMessage);   // 0x0000000140A7DEB0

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
struct Responder { void* p; };
struct ICreate
{
    virtual void Destroy(int nFlags);
    virtual Shared<Message_14135A860> Create();
};
// Makes an empty message of the kind that a method takes.
struct CreateFunction
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline ICreate* Get() const { return (*(unsigned char*)&nValue & 1) ? (ICreate*)(nValue & ~1ull) : (ICreate*)this; }
    __forceinline Shared<Message_14135A860> operator()() const { return Get()->Create(); }
};
// What a method of a service does with a request.
struct Method
{
    Method* pNext;                          // 0x00
    unsigned long long nKey;                // 0x08
    char a10[0x90 - 0x10];
    Function<Responder, Message_14135A860*> tCall;   // 0x90
    char aB8[0xE0 - 0xB8];
    CreateFunction tCreate;                 // 0xE0
};
struct Methods
{
    unsigned long long a00;                 // 0x00
    unsigned long long nBuckets;            // 0x08
    Method** ppBuckets;                     // 0x10

    static __forceinline unsigned long long Hash(unsigned long long n)
    {
        n ^= n >> 33;
        n *= 0xFF51AFD7ED558CCDull;
        n ^= n >> 33;
        n *= 0xC4CEB9FE1A85EC53ull;
        n ^= n >> 33;
        return n;
    }
    __forceinline Method** FindSlot(unsigned long long nKey) const
    {
        Method** ppNode = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Method* pNode = *ppNode; pNode; pNode = *ppNode)
        {
            if (nKey == pNode->nKey)
                break;
            ppNode = &pNode->pNext;
        }
        return ppNode;
    }
    __forceinline Method* Find(unsigned long long nKey) const { return ppBuckets ? *FindSlot(nKey) : nullptr; }
};
// Who sent a request.
struct Sender
{
    void* p00;                              // 0x00
    Text_1413A0190 tAddress;                // 0x08
};
struct UdpRpc
{
    char a00[0x48];
    Methods tMethods;                       // 0x48

    void OnRequest(Sender tSender, const char* pData, unsigned long long nSize);
};

// Hands a call that came in by UDP to the method it is for.
// 0x00000001413785C0
void UdpRpc::OnRequest(Sender tSender, const char* pData, unsigned long long nSize)
{
    UdpRequest tRequest;
    if (!sub_0000000140A7DEB0(pData, (int)nSize, (Message_14135A860*)&tRequest))
    {
        LOG_ERROR_Log << "Failed to parse Udp Rpc incoming request";
    }
    else
    {
    const Method* const pMethod = tMethods.Find((unsigned long long)tRequest.service_hash_ << 32 | tRequest.method_id_);
    if (pMethod)
    {
        const Shared<Message_14135A860> tMessage = pMethod->tCreate();
        if (!sub_0000000140A7DEB0(tRequest.payload_->pData, (int)tRequest.payload_->nSize, tMessage.pObject))
            LOG_ERROR_Log << "Failed to parse payload for Udp Rpc incoming request";
        else
            pMethod->tCall(Responder{ nullptr }, tMessage.pObject);
    }
    else
        LOG_ERROR_Log << "Failed to find method for Udp Rpc incoming request: <" << tRequest.service_hash_ << ", " << tRequest.method_id_ << ">";
    }
}
