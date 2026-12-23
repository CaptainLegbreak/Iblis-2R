// iblis: std:c++17
#include <atomic>
#include <new>
#include <algorithm>
// A string with its own storage.
struct Bytes;
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    __forceinline String_140035890& append(const Bytes& tMore);
    __forceinline void clear() { pData[0] = 0; nSize = 0; }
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
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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
    virtual void Invoke(const A&... a);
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
extern "C" void* memcpy(void*, const void*, size_t);   // 0x00000001415714E0
struct Stream_1410E8510;
Stream_1410E8510* sub_00000001410E8510(Stream_1410E8510* pStream, char nChar);   // 0x00000001410E8510
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, unsigned char nValue)
{
    return *(sub_0000000140326C60_Stream*)sub_00000001410E8510((Stream_1410E8510*)&tStream, nValue);
}
enum Opcode : unsigned char { OP_CONTINUE = 0, OP_TEXT = 1, OP_BINARY = 2, OP_CLOSE = 8, OP_PING = 9, OP_PONG = 10 };
// The head of a frame.
struct Frame
{
    bool bFinal;                            // 0x00
    char a01[3];
    unsigned char nOpcode;                  // 0x04
    bool bMasked;                           // 0x05
    unsigned long long nLength;             // 0x08
};
struct SharedFrame
{
    Frame* pObject;                         // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline void reset()
    {
        Counts* const pOld = pCounts;
        pObject = nullptr;
        pCounts = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline Frame* operator->() const { return pObject; }
};
struct SharedText
{
    String_140035890* pObject;              // 0x00
    Counts* pCounts;                        // 0x08
    __forceinline String_140035890* operator->() const { return pObject; }
    __forceinline String_140035890& operator*() const { return *pObject; }
};
// The bytes received so far.
struct Received
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct WebSocketReader
{
    Function<String_140035890> tOnPing;       // 0x00
    Function<String_140035890> tOnPong;       // 0x28
    Function<> tOnClose;      // 0x50
    Function<int, bool> tOnMessage;     // 0x78
    SharedText pMessage;                    // 0xA0
    char* pBuffer;                          // 0xB0
    unsigned long long nBuffered;           // 0xB8
    unsigned long long nC0;                 // 0xC0
    SharedFrame pFrame;                     // 0xC8
    unsigned long long nD8;                 // 0xD8
    unsigned long long nRead;               // 0xE0
    unsigned long long nFrameRead;          // 0xE8
    unsigned char aMask[4];                 // 0xF0

    bool ReadPayload();
};


// A copy of some bytes.
struct Bytes
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Bytes(const char* pText, unsigned long long nLength)
    {
        if (nLength >= sizeof(aBuffer))
        {
            pData = (char*)((IAllocator*)sub_0000000140BB4BD0())->Allocate(nLength + 1, 16);
            nCapacity = nLength;
            bNotOwned = 0;
        }
        else
        {
            pData = aBuffer;
            nCapacity = 15;
            bNotOwned = 1;
        }
        memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline ~Bytes()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
__forceinline String_140035890& String_140035890::append(const Bytes& tMore) { return append(tMore.pData, tMore.nSize); }

__forceinline void Tell(const Function<int, bool>& tCall, int nKind, bool bFinal) { tCall(nKind, bFinal); }

__forceinline bool KindOf(unsigned char nOpcode, int& nKind)
{
    if (nOpcode == OP_BINARY)
        nKind = 1;
    else if (nOpcode == OP_TEXT)
        nKind = 2;
    else
        return false;
    return true;
}

// Takes the bytes of the current frame that have come in; a whole frame goes to whoever waits for its kind.
// 0x00000001413A9BB0
bool WebSocketReader::ReadPayload()
{
    const char* const pRead = pBuffer + nRead;
    const unsigned long long nLeft = pFrame.pObject->nLength - nFrameRead;
    const unsigned long long nCount = std::min<unsigned long long>(pBuffer + nBuffered - pRead, nLeft);
    pMessage.pObject->append(Bytes(pRead, nCount));
    nRead += nCount;
    nFrameRead += nCount;
    if (pMessage.pObject->nSize != pFrame.pObject->nLength)
        return true;
    {
        if (pFrame.pObject->bMasked)
        {
            unsigned long long nMask = 0;
            for (unsigned long long i = 0; i < pMessage.pObject->nSize; ++i)
            {
                pMessage.pObject->pData[i] ^= aMask[nMask];
                nMask = (nMask + 1) & 3;
            }
        }
        int nKind;
        if (KindOf(pFrame.pObject->nOpcode, nKind))
        {
        if (nFrameRead == pFrame.pObject->nLength)
            nFrameRead = 0;
        if (pFrame.pObject->bFinal)
            Tell(tOnMessage, nKind, true);
        else
            Tell(tOnMessage, nKind, false);
        {
            Counts* const pOld = pFrame.pCounts;
            pFrame.pObject = nullptr;
            pFrame.pCounts = nullptr;
            if (pOld)
                pOld->Release();
        }
        pMessage.pObject->clear();
        return true;
        }
        if (pFrame.pObject->nOpcode == OP_PING)
        {
            if (tOnPing.Get())
                tOnPing(*pMessage.pObject);
        }
        else if (pFrame.pObject->nOpcode == OP_PONG)
        {
            if (tOnPong.Get())
                tOnPong(*pMessage.pObject);
        }
        else if (pFrame.pObject->nOpcode == OP_CLOSE)
        {
            if (tOnClose.Get())
                tOnClose();
        }
        else
        {
            LOG_ERROR_Log << "Unhandled websocket opcode: " << pFrame.pObject->nOpcode;
            return false;
        }
        pMessage.pObject->clear();
        {
            Counts* const pOld = pFrame.pCounts;
            pFrame.pCounts = nullptr;
            pFrame.pObject = nullptr;
            if (pOld)
                pOld->Release();
        }
        nFrameRead = 0;
    }
    return true;
}
