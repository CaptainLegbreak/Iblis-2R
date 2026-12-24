#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

// A string with its own storage.
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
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

struct Sink_1412DCE90
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412DCE90
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412DCE90* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412DCE90
{
    void* aData[0x11];

    Writer_1412DCE90();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412DCE90
{
    Category_1412DCE90** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412DCE90 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412DCE90(Category_1412DCE90*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412DCE90();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412DCE90()
{
    Category_1412DCE90* pCategory = (*(Category_1412DCE90**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_1412DCE90(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412DCE90() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412DCE90 if (IsLogged_1412DCE90(4)) *LogMessage_1412DCE90((*(Category_1412DCE90**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1412DCE90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412DCE90() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1412DCE90(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412DCE90(const Text_1412DCE90& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_1412DCE90()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412DCE90& Append(const char* pText, unsigned long long nLength) { return *(Text_1412DCE90*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_1412DCE90
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const unsigned long long& nError);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Slot_1412DCE90
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline ICallback_1412DCE90* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_1412DCE90*)(nValue & ~1ull) : (ICallback_1412DCE90*)this;
    }
    __forceinline void operator()(unsigned long long nError) { Get()->Invoke(nError); }
    __forceinline void Clear()
    {
        ICallback_1412DCE90* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct JsonValue_1412DD920
{
    union
    {
        const char* pString;
        unsigned long long nValue;
    };                                      // 0x00
    unsigned char nType;                    // 0x08  4: string
    unsigned char nAllocated;               // 0x09
    unsigned short nPad0A;
    unsigned int nPad0C;
    void* pComments;                        // 0x10

    JsonValue_1412DD920(const JsonValue_1412DD920& tOther);   // 0x00000001414A80F0
    ~JsonValue_1412DD920();                 // 0x00000001414A83A0
    const JsonValue_1412DD920& operator[](const char* szKey) const;   // 0x00000001414A8EB0
};
__forceinline void Assign_1412DCE90(void* pString, const char* szText)
{
    if (*szText)
        ((String_1400357E0*)pString)->assign(szText, strlen(szText));
    else
        ((String_1400357E0*)pString)->assign(szText, 0);
}
struct Agent_1412DCE90
{
    char pad00[0x80];
    char aAuthorization[0x28];              // 0x80
};
struct Authorize_1412DCE90
{
    Slot_1412DCE90 tCallback;              // 0x00
    Agent_1412DCE90* pAgent;               // 0x28

    void OnDone(unsigned long long nError, const JsonValue_1412DD920& tAnswer);
};
// Keeps the authorization that the agent answered with, and tells the callback how it went.
// 0x00000001412DCE90
void Authorize_1412DCE90::OnDone(unsigned long long nError, const JsonValue_1412DD920& tAnswer)
{
    if (nError)
    {
        LOG_ERROR_1412DCE90 << "Agent failed to authorize";
        tCallback(nError);
        return;
    }
    JsonValue_1412DD920 tValue(tAnswer["authorization"]);
    if (tValue.nType == 4)
    {
        Assign_1412DCE90(pAgent->aAuthorization, tValue.pString);
        tCallback(0);
    }
    else
    {
        LOG_ERROR_1412DCE90 << "Invalid JSON format";
        tCallback(0xA00000001ULL);
    }
}
