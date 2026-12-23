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

struct Sink_14132DC30
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14132DC30
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14132DC30* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_14132DC30
{
    void* aData[0x11];

    Writer_14132DC30();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14132DC30
{
    Category_14132DC30** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14132DC30 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14132DC30(Category_14132DC30*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14132DC30();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_14132DC30()
{
    Category_14132DC30* pCategory = (*(Category_14132DC30**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_14132DC30(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_14132DC30() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_14132DC30 if (IsLogged_14132DC30(4)) *LogMessage_14132DC30((*(Category_14132DC30**)g_0000000141EBD570), 4, "", 0).Stream()

struct Guid_14132DC30 { unsigned char aData[16]; };
extern const Guid_14132DC30 g_00000001417F8608;   // 0x00000001417F8608
extern const Guid_14132DC30 g_00000001417F8660;   // 0x00000001417F8660
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const Guid_14132DC30& tClass, void* pOuter, unsigned long nContext, const Guid_14132DC30& tInterface, void** ppObject);
struct IApplication_14132DC30
{
    virtual long __stdcall QueryInterface(const Guid_14132DC30& tInterface, void** ppObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetTypeInfoCount(unsigned int* pCount) = 0;
    virtual long __stdcall GetTypeInfo(unsigned int n, unsigned long nLocale, void** ppInfo) = 0;
    virtual long __stdcall GetIDsOfNames(const Guid_14132DC30& t, wchar_t** p, unsigned int n, unsigned long nLocale, long* pIds) = 0;
    virtual long __stdcall Invoke(long n, const Guid_14132DC30& t, unsigned long nLocale, unsigned short nFlags, void* pParams, void* pResult, void* pInfo, unsigned int* pArg) = 0;
    virtual long __stdcall get_Name(wchar_t** pName) = 0;
    virtual long __stdcall put_Name(wchar_t* pName) = 0;
    virtual long __stdcall get_ProcessImageFileName(wchar_t** pName) = 0;
    virtual long __stdcall put_ProcessImageFileName(wchar_t* pName) = 0;
};
struct IApplications_14132DC30
{
    virtual long __stdcall QueryInterface(const Guid_14132DC30& tInterface, void** ppObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetTypeInfoCount(unsigned int* pCount) = 0;
    virtual long __stdcall GetTypeInfo(unsigned int n, unsigned long nLocale, void** ppInfo) = 0;
    virtual long __stdcall GetIDsOfNames(const Guid_14132DC30& t, wchar_t** p, unsigned int n, unsigned long nLocale, long* pIds) = 0;
    virtual long __stdcall Invoke(long n, const Guid_14132DC30& t, unsigned long nLocale, unsigned short nFlags, void* pParams, void* pResult, void* pInfo, unsigned int* pArg) = 0;
    virtual long __stdcall get_Count(long* pCount) = 0;
    virtual long __stdcall Add(IApplication_14132DC30* pApplication) = 0;
};
struct Reference_14132DC30
{
    IApplication_14132DC30* p;

    __forceinline Reference_14132DC30() : p(nullptr) {}
    __forceinline ~Reference_14132DC30() { if (p) p->Release(); }
    __forceinline IApplication_14132DC30* operator->() const { return p; }
};
struct OutStream_1410E7FB0;
OutStream_1410E7FB0* sub_00000001410E7FB0(OutStream_1410E7FB0* pStream, unsigned long long nValue);   // 0x00000001410E7FB0
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, unsigned long long nValue)
{
    return (sub_0000000140326C60_Stream&)*sub_00000001410E7FB0((OutStream_1410E7FB0*)&tStream, nValue);
}
// What the lambda captured.
struct AddApplication_14132DC30
{
    long& nResult;                          // 0x00
    IApplications_14132DC30*& pApplications;   // 0x08

    long operator()(wchar_t* const& szPath, wchar_t* const& szName) const;
};
// Makes a firewall entry for the program and adds it to the list.
// 0x000000014132DC30
long AddApplication_14132DC30::operator()(wchar_t* const& szPath, wchar_t* const& szName) const
{
    Reference_14132DC30 tApplication;
    nResult = CoCreateInstance(g_00000001417F8608, nullptr, 1, g_00000001417F8660, (void**)&tApplication.p);
    if (nResult < 0)
    {
        LOG_ERROR_14132DC30 << "Failed get INetFwAuthorizedApplication interface: " << (unsigned long long)(long long)nResult;
        return nResult;
    }
    tApplication->put_ProcessImageFileName(szName);
    tApplication->put_Name(szPath);
    return pApplications->Add(tApplication.p);
}
