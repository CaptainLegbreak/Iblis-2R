// iblis: std:c++17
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

struct Sink_141353710
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_141353710
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_141353710* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_141353710
{
    void* aData[0x11];

    Writer_141353710();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_141353710
{
    Category_141353710** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_141353710 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_141353710(Category_141353710*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_141353710();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_141353710()
{
    Category_141353710* pCategory = (*(Category_141353710**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_141353710(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_141353710() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_141353710 if (IsLogged_141353710(4)) *LogMessage_141353710((*(Category_141353710**)g_0000000141EBD570), 4, "", 0).Stream()


struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141353710
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141353710() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_141353710(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_141353710(const Text_141353710& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_141353710()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_141353710& Append(const char* pText, unsigned long long nLength) { return *(Text_141353710*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

struct Method_141353710
{
    unsigned int nService;                  // 0x00
    unsigned int nMethod;                   // 0x04
    StringView tName;                       // 0x08
};
struct Object_1413526D0;
struct Map_141357F60
{
    Object_1413526D0* sub_0000000141357F60(const unsigned long long& nKeyRef);   // 0x0000000141357F60
};
void* sub_0000000141356CD0(void* pEntry, const Method_141353710* pMethod);   // 0x0000000141356CD0
// iblis: differs the same record under this file's name
Text_141353710* sub_0000000141168140(void* pNames, const Method_141353710* pKey);   // 0x0000000141168140
// iblis: differs the same record under this file's name
struct IMethods_141353710
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Register(unsigned int nService, unsigned int nMethod, const Text_141353710& tName);
};
struct IRoutes_141353710
{
    virtual void Slot0();
    virtual void Add(const Text_141353710* pService, const StringView& tName, unsigned int nService, unsigned int nMethod);
};
struct Key_141353710
{
    void* p;
    __forceinline void Set(const unsigned long long& n) { p = (void*)n; }
};
struct String_140CA9E50;
struct Map_141357E90;
void** sub_0000000141357E90(Map_141357E90* pMap, const String_140CA9E50* pKey);   // 0x0000000141357E90
struct Keys_141353710
{
    char a[8];
    __forceinline Key_141353710& operator[](const Text_141353710& tName) { return *(Key_141353710*)sub_0000000141357E90((Map_141357E90*)this, (const String_140CA9E50*)&tName); }
};
struct Methods_141353710
{
    void* p00;                              // 0x00
    IRoutes_141353710* pRoutes;            // 0x08
    char pad10[0x8];
    IMethods_141353710* pSink;                        // 0x18
    bool bKeepNames;                        // 0x20
    char pad21[0x2F];
    Map_141357F60 tMethods;                 // 0x50
    char pad51[0x7F];
    char aNames[0x20];                      // 0xD0
    Keys_141353710 aKeys;                          // 0xF0

    void Add(const Method_141353710& tMethod);
};
template <int N> __forceinline Text_141353710 operator+(const Text_141353710& tLeft, const char (&szRight)[N])
{
    return Text_141353710(Text_141353710(tLeft).Append(szRight, N - 1));
}
// Keeps a method under its two numbers and announces it by its full name.
// 0x0000000141353710
void Methods_141353710::Add(const Method_141353710& tMethod)
{
    const unsigned long long nKey = ((unsigned long long)tMethod.nService << 32) | tMethod.nMethod;
    if (nKey == 0)
    {
        LOG_ERROR_141353710 << "Attempted to register method with same key as Unknown Key (0).";
        return;
    }
    sub_0000000141356CD0(tMethods.sub_0000000141357F60(nKey), &tMethod);
    pRoutes->Add(sub_0000000141168140(aNames, &tMethod), tMethod.tName, tMethod.nService, tMethod.nMethod);
    pSink->Register(tMethod.nService, tMethod.nMethod, (*sub_0000000141168140(aNames, &tMethod) + ".Inbound.").Append(tMethod.tName.pData, tMethod.tName.nSize));
    if (bKeepNames)
        aKeys[(*sub_0000000141168140(aNames, &tMethod) + ".").Append(tMethod.tName.pData, tMethod.tName.nSize)].Set(nKey);
}

