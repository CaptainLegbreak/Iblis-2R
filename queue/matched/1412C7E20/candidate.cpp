// iblis: std:c++17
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

struct Sink_1412C7E20
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412C7E20
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412C7E20* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412C7E20
{
    void* aData[0x11];

    Writer_1412C7E20();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412C7E20
{
    Category_1412C7E20** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412C7E20 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412C7E20(Category_1412C7E20*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412C7E20();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412C7E20()
{
    Category_1412C7E20* pCategory = (*(Category_1412C7E20**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1412C7E20(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412C7E20() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412C7E20 if (IsLogged_1412C7E20(4)) *LogMessage_1412C7E20((*(Category_1412C7E20**)g_0000000141DCE1A0), 4, "", 0).Stream()


struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1412C7E20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412C7E20() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1412C7E20(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412C7E20(const Text_1412C7E20& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_1412C7E20()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412C7E20& Append(const char* pText, unsigned long long nLength) { return *(Text_1412C7E20*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

struct Method_1412C7E20
{
    unsigned int nService;                  // 0x00
    unsigned int nMethod;                   // 0x04
    StringView tName;                       // 0x08
};
struct Object_1412C7030;
struct Map_1412CCA00
{
    Object_1412C7030* sub_00000001412CCA00(const unsigned long long& nKeyRef);   // 0x00000001412CCA00
};
void* sub_00000001412CB630(void* pEntry, const Method_1412C7E20* pMethod);   // 0x00000001412CB630
// iblis: differs the same record under this file's name
Text_1412C7E20* sub_00000001410E3C90(void* pNames, const Method_1412C7E20* pKey);   // 0x00000001410E3C90
// iblis: differs the same record under this file's name
struct IMethods_1412C7E20
{
    virtual void Slot0();
    virtual void Register(unsigned int nService, unsigned int nMethod, const Text_1412C7E20& tName);
};
struct Methods_1412C7E20
{
    char pad00[0x18];
    IMethods_1412C7E20* pSink;                        // 0x18
    char pad20[0x50];
    Map_1412CCA00 tMethods;                 // 0x70
    char pad71[0x5F];
    char aNames[8];                         // 0xD0

    void Add(const Method_1412C7E20& tMethod);
};
template <int N> __forceinline Text_1412C7E20 operator+(const Text_1412C7E20& tLeft, const char (&szRight)[N])
{
    return Text_1412C7E20(Text_1412C7E20(tLeft).Append(szRight, N - 1));
}
// Keeps a method under its two numbers and announces it by its full name.
// 0x00000001412C7E20
void Methods_1412C7E20::Add(const Method_1412C7E20& tMethod)
{
    const unsigned long long nKey = ((unsigned long long)tMethod.nService << 32) | tMethod.nMethod;
    if (nKey == 0)
    {
        LOG_ERROR_1412C7E20 << "Attempted to register method with same key as Unknown Key (0).";
        return;
    }
    sub_00000001412CB630(tMethods.sub_00000001412CCA00(nKey), &tMethod);
    pSink->Register(tMethod.nService, tMethod.nMethod, (*sub_00000001410E3C90(aNames, &tMethod) + ".Outbound.").Append(tMethod.tName.pData, tMethod.tName.nSize));
}
