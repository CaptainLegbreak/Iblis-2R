#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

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

struct Sink_1412FEC40
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412FEC40
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412FEC40* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412FEC40
{
    void* aData[0x11];

    Writer_1412FEC40();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412FEC40
{
    Category_1412FEC40** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412FEC40 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412FEC40(Category_1412FEC40*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412FEC40();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412FEC40()
{
    Category_1412FEC40* pCategory = (*(Category_1412FEC40**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1412FEC40(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412FEC40() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412FEC40 if (IsLogged_1412FEC40(4)) *LogMessage_1412FEC40((*(Category_1412FEC40**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_1412FEC40
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const bool& bDone);
};
struct Slot_1412FEC40
{
    unsigned long long nValue;

    __forceinline ICallback_1412FEC40* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_1412FEC40*)(nValue & ~1ull) : (ICallback_1412FEC40*)this;
    }
    __forceinline void operator()(bool bDone) { Get()->Invoke(bDone); }
};

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1412FEC40
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412FEC40(const char* pText, unsigned long long nSize) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nSize); }
    __forceinline ~Text_1412FEC40()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct Object_1412FE5A0
{
    void* p00;                              // 0x00
    StringView tName;                       // 0x08
    char pad18[0x28];
    int nState;                             // 0x40
    int nLastState;                         // 0x44

    void sub_00000001412FE5A0(void* pArg);   // 0x00000001412FE5A0
    void sub_00000001412FE920(Slot_1412FEC40* pCallback);   // 0x00000001412FE920
};
struct Flush_1412FEC40
{
    Object_1412FE5A0* pObject;              // 0x00
    Slot_1412FEC40 tCallback;              // 0x08

    void OnDone(bool bDone);
};
// A flush came back: goes on with the next step, or logs the failure, stops and tells the callback.
// 0x00000001412FEC40
void Flush_1412FEC40::OnDone(bool bDone)
{
    if (bDone)
    {
        pObject->sub_00000001412FE920(&tCallback);
        return;
    }
    pObject->nLastState = pObject->nState;
    pObject->nState = -1;
    LOG_ERROR_1412FEC40 << pObject->tName << " Flush Failed";
    {
        Object_1412FE5A0* pTarget = pObject;
        Text_1412FEC40 tText("Failed", 6);
        pTarget->sub_00000001412FE5A0(&tText);
    }
    tCallback(false);
}
