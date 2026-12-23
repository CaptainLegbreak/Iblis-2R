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

struct Sink_14138DB40
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14138DB40
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14138DB40* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_14138DB40
{
    void* aData[0x11];

    Writer_14138DB40();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14138DB40
{
    Category_14138DB40** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14138DB40 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14138DB40(Category_14138DB40*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14138DB40();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_14138DB40()
{
    Category_14138DB40* pCategory = (*(Category_14138DB40**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_14138DB40(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_14138DB40() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_14138DB40 if (IsLogged_14138DB40(4)) *LogMessage_14138DB40((*(Category_14138DB40**)g_0000000141EBD570), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_14138DB40
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const bool& bDone);
};
struct Slot_14138DB40
{
    unsigned long long nValue;

    __forceinline ICallback_14138DB40* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_14138DB40*)(nValue & ~1ull) : (ICallback_14138DB40*)this;
    }
    __forceinline void operator()(bool bDone) { Get()->Invoke(bDone); }
};

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14138DB40
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14138DB40(const char* pText, unsigned long long nSize) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nSize); }
    __forceinline ~Text_14138DB40()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct Object_14138D4A0
{
    void* p00;                              // 0x00
    StringView tName;                       // 0x08
    char pad18[0x28];
    int nState;                             // 0x40
    int nLastState;                         // 0x44

    void sub_000000014138D4A0(void* pArg);   // 0x000000014138D4A0
    void sub_000000014138D820(Slot_14138DB40* pCallback);   // 0x000000014138D820
};
struct Flush_14138DB40
{
    Object_14138D4A0* pObject;              // 0x00
    Slot_14138DB40 tCallback;              // 0x08

    void OnDone(bool bDone);
};
// A flush came back: goes on with the next step, or logs the failure, stops and tells the callback.
// 0x000000014138DB40
void Flush_14138DB40::OnDone(bool bDone)
{
    if (bDone)
    {
        pObject->sub_000000014138D820(&tCallback);
        return;
    }
    pObject->nLastState = pObject->nState;
    pObject->nState = -1;
    LOG_ERROR_14138DB40 << pObject->tName << " Flush Failed";
    {
        Object_14138D4A0* pTarget = pObject;
        Text_14138DB40 tText("Failed", 6);
        pTarget->sub_000000014138D4A0(&tText);
    }
    tCallback(false);
}
