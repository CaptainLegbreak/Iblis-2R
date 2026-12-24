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

struct Sink_1412D4240
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412D4240
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412D4240* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412D4240
{
    void* aData[0x11];

    Writer_1412D4240();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412D4240
{
    Category_1412D4240** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412D4240 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412D4240(Category_1412D4240*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412D4240();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412D4240()
{
    Category_1412D4240* pCategory = (*(Category_1412D4240**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1412D4240(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412D4240() <= nLevel && sub_00000001412A3480(nLevel);
}

struct Client_1412D4240
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Close();

    void OnError(const StringView& tText);
};

// Logs the error and closes the connection.
// 0x00000001412D4240
void Client_1412D4240::OnError(const StringView& tText)
{
    if (IsLogged_1412D4240(4))
        sub_00000001402DD770(sub_00000001402DD770(LogMessage_1412D4240((*(Category_1412D4240**)g_0000000141DCE1A0), 4, "", 0).Stream(), "OnConnectionError: ", sizeof("OnConnectionError: ") - 1), tText.pData, tText.nSize);
    Close();
}

