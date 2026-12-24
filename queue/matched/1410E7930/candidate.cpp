#include <new>
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    explicit String(const char* pText) : String(pText, *pText ? strlen(pText) : 0) {}
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer
{
    StreamBuffer() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* pGetStart;    // 0x08
    char* pGet;         // 0x10
    char* pGetEnd;      // 0x18
    char* pPutStart;    // 0x20
    char* pPut;         // 0x28
    char* pPutEnd;      // 0x30
};
struct StringBuffer : StreamBuffer   // vtable 0x0000000141732118
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001403265B0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326920

    const char* GetCString()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return tText.pData;
    }
    String GetText()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return String(tText.pData, tText.nSize);
    }

    String tText;   // 0x38
    int nMode;      // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141732110
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326AF0
};
extern const char g_0000000141792910[];   // 0x0000000141792910
struct __declspec(novtable) StringStream : OutStream   // vtable 0x0000000141792910
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline StringStream() : OutStream(&tBuffer), tBuffer(SetVtable()) {}
    __forceinline int SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_0000000141792910;
        return 0x10;
    }
    ~StringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C804E0

    StringBuffer tBuffer;   // 0x08
};
struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60
inline OutStream& operator<<(OutStream& tStream, const String& tText)
{
    return *(OutStream*)sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, tText.pData, tText.nSize);
}

// A chained hash table.
template <class Node>
struct Iterator
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10

    Iterator() : pNode(nullptr), ppBucket(nullptr), ppEnd(nullptr) {}
    Iterator(Node** ppFirst, Node** ppLast) : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            ++*this;
    }
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
    bool operator!=(const Iterator& t) const { return pNode != t.pNode; }
    Node& operator*() const { return *pNode; }
};
template <class Node>
struct Map
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Iterator<Node> begin() const
    {
        if (!ppBuckets)
            return end();
        Iterator<Node> t(ppBuckets, ppBuckets + nBuckets);
        return t;
    }
    Iterator<Node> end() const { return Iterator<Node>(); }
};

sub_0000000140326C60_Stream* sub_0000000140326CD0(sub_0000000140326C60_Stream* pThis, const char* pString);   // 0x0000000140326CD0
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern const char g_00000001417DD020[];   // 0x00000001417DD020

// The generated message bgs.protocol.SemanticVersion.
struct Message_141208F80
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nMajor;                    // 0x18
    unsigned int nMinor;                    // 0x1C
    ProtoString_1413B9650* pVersion;        // 0x20
    unsigned int nPatch;                    // 0x28

    Message_141208F80() : pVtbl(g_00000001417DD020), pMetadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        nMajor = 0;
        nMinor = 0;
        pVersion = g_0000000141DEAF58;
        nPatch = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ProtoString_1413B9650* release_version()
    {
        aHasBits[0] &= ~0x8u;
        if (pVersion == g_0000000141DEAF58)
            return nullptr;
        ProtoString_1413B9650* pTaken = pVersion;
        pVersion = g_0000000141DEAF58;
        return pTaken;
    }
};
void sub_0000000141208F80(Message_141208F80* __restrict pMessage);   // 0x0000000141208F80
struct SemanticVersion : Message_141208F80
{
    ~SemanticVersion() { sub_0000000141208F80(this); }
};
void sub_0000000141130FF0(Message_141208F80* pVersion);   // 0x0000000141130FF0

struct OutStream_1410E7FB0;
struct Stream_1410E8510;
OutStream_1410E7FB0* sub_00000001410E7FB0(OutStream_1410E7FB0* pStream, unsigned long long nValue);   // 0x00000001410E7FB0
Stream_1410E8510* sub_00000001410E84C0(Stream_1410E8510* pStream);   // 0x00000001410E84C0
sub_0000000140326C60_Stream* sub_0000000140326CD0(sub_0000000140326C60_Stream* pThis, const char* pString);   // 0x0000000140326CD0
template <unsigned long long N>
inline OutStream& operator<<(OutStream& tStream, const char (&szText)[N])
{
    return *(OutStream*)sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, szText, N - 1);
}
inline OutStream& Print(OutStream& tStream, const char* szText) { return *(OutStream*)sub_0000000140326CD0((sub_0000000140326C60_Stream*)&tStream, szText); }
inline OutStream& operator<<(OutStream& tStream, const void* p) { return *(OutStream*)sub_00000001410E7FB0((OutStream_1410E7FB0*)&tStream, (unsigned long long)p); }

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct Session_1410FC580;
void sub_00000001410FC580(Session_1410FC580* pSession);   // 0x00000001410FC580
struct Condition
{
    void Broadcast();   // 0x00000001410E81C0
};

struct Service_1410E7930
{
    virtual void Slot0();
    virtual void Start();
};
struct Node_1410E7930
{
    Node_1410E7930* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Service_1410E7930* pService;            // 0x10
};
struct Client_1410E7930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool InitializeLow();           // 0x18
    char pad08[0x30];
    Map<Node_1410E7930> tServices;          // 0x38
    Condition tStarted;                     // 0x58
    char pad59[0xB8 - 0x59];
    Session_1410FC580* pSession;            // 0xB8
    char padC0[0xE8 - 0xC0];
    bool bStarted;                          // 0xE8

    bool Initialize();
};

// The line the client writes when it starts.
__forceinline String VersionText()
{
    SemanticVersion tVersion;
    sub_0000000141130FF0(&tVersion);
    StringStream tStream;
    OutStream& tOut = tStream << "initializing ";
    sub_00000001410E84C0((Stream_1410E8510*)&Print((tOut << tVersion.release_version()) << " ", "win32-x86_64-vc141-release"));
    return String(tStream.tBuffer.GetCString());
}

// Starts the Battle.net client: writes its version, brings the low level up and starts every service.
// 0x00000001410E7930
bool Client_1410E7930::Initialize()
{
    const String tText = VersionText();
    if (!InitializeLow())
    {
        sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "Failed to initialize bgs_low.");
        return false;
    }
    sub_00000001410FC580(pSession);
    Slot2();
    for (const Node_1410E7930& tNode : tServices)
        tNode.pService->Start();
    bStarted = true;
    tStarted.Broadcast();
    return true;
}
