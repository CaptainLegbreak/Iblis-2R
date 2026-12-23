#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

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

struct Sink_14136B850
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14136B850
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14136B850* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_14136B850
{
    void* aData[0x11];

    Writer_14136B850();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14136B850
{
    Category_14136B850** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14136B850 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14136B850(Category_14136B850*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14136B850();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_14136B850()
{
    Category_14136B850* pCategory = (*(Category_14136B850**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_14136B850(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_14136B850() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_14136B850 if (IsLogged_14136B850(4)) *LogMessage_14136B850((*(Category_14136B850**)g_0000000141EBD570), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14136B850
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14136B850() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_14136B850(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14136B850(const Text_14136B850& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_14136B850()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14136B850& Append(const char* pText, unsigned long long nLength) { return *(Text_14136B850*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_14136B850
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const unsigned long long& nError);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_14136B850
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline ICallback_14136B850* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_14136B850*)(nValue & ~1ull) : (ICallback_14136B850*)this;
    }
    __forceinline void operator()(unsigned long long nError) { Get()->Invoke(nError); }
    __forceinline void Clear()
    {
        ICallback_14136B850* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct JsonValue_14136C180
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

    JsonValue_14136C180(const JsonValue_14136C180& tOther);   // 0x0000000141536730
    ~JsonValue_14136C180();                 // 0x00000001415369E0
    const JsonValue_14136C180& operator[](const char* szKey) const;   // 0x00000001415374F0
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
__forceinline void Assign_14136B850(void* pString, const char* szText)
{
    if (*szText)
        sub_0000000140069E00(pString, szText, strlen(szText));
    else
        sub_0000000140069E00(pString, szText, 0);
}
struct Agent_14136B850
{
    char pad00[0x80];
    char aAuthorization[0x28];              // 0x80
};
struct Authorize_14136B850
{
    Slot_14136B850 tCallback;              // 0x00
    Agent_14136B850* pAgent;               // 0x28

    void OnDone(unsigned long long nError, const JsonValue_14136C180& tAnswer);
};
// Keeps the authorization that the agent answered with, and tells the callback how it went.
// 0x000000014136B850
void Authorize_14136B850::OnDone(unsigned long long nError, const JsonValue_14136C180& tAnswer)
{
    if (nError)
    {
        LOG_ERROR_14136B850 << "Agent failed to authorize";
        tCallback(nError);
        return;
    }
    JsonValue_14136C180 tValue(tAnswer["authorization"]);
    if (tValue.nType == 4)
    {
        Assign_14136B850(pAgent->aAuthorization, tValue.pString);
        tCallback(0);
    }
    else
    {
        LOG_ERROR_14136B850 << "Invalid JSON format";
        tCallback(0xA00000001ULL);
    }
}
