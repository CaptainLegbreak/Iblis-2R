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

struct Sink_1412A7680
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412A7680
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412A7680* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412A7680
{
    void* aData[0x11];

    Writer_1412A7680();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412A7680
{
    Category_1412A7680** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412A7680 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412A7680(Category_1412A7680*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412A7680();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412A7680()
{
    Category_1412A7680* pCategory = (*(Category_1412A7680**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1412A7680(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412A7680() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412A7680 if (IsLogged_1412A7680(4)) *LogMessage_1412A7680((*(Category_1412A7680**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct Guid_1412A7680 { unsigned char aData[16]; };
extern const Guid_1412A7680 g_000000014170B010;   // 0x000000014170B010
extern const Guid_1412A7680 g_000000014170B068;   // 0x000000014170B068
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const Guid_1412A7680& tClass, void* pOuter, unsigned long nContext, const Guid_1412A7680& tInterface, void** ppObject);
struct IApplication_1412A7680
{
    virtual long __stdcall QueryInterface(const Guid_1412A7680& tInterface, void** ppObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetTypeInfoCount(unsigned int* pCount) = 0;
    virtual long __stdcall GetTypeInfo(unsigned int n, unsigned long nLocale, void** ppInfo) = 0;
    virtual long __stdcall GetIDsOfNames(const Guid_1412A7680& t, wchar_t** p, unsigned int n, unsigned long nLocale, long* pIds) = 0;
    virtual long __stdcall Invoke(long n, const Guid_1412A7680& t, unsigned long nLocale, unsigned short nFlags, void* pParams, void* pResult, void* pInfo, unsigned int* pArg) = 0;
    virtual long __stdcall get_Name(wchar_t** pName) = 0;
    virtual long __stdcall put_Name(wchar_t* pName) = 0;
    virtual long __stdcall get_ProcessImageFileName(wchar_t** pName) = 0;
    virtual long __stdcall put_ProcessImageFileName(wchar_t* pName) = 0;
};
struct IApplications_1412A7680
{
    virtual long __stdcall QueryInterface(const Guid_1412A7680& tInterface, void** ppObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetTypeInfoCount(unsigned int* pCount) = 0;
    virtual long __stdcall GetTypeInfo(unsigned int n, unsigned long nLocale, void** ppInfo) = 0;
    virtual long __stdcall GetIDsOfNames(const Guid_1412A7680& t, wchar_t** p, unsigned int n, unsigned long nLocale, long* pIds) = 0;
    virtual long __stdcall Invoke(long n, const Guid_1412A7680& t, unsigned long nLocale, unsigned short nFlags, void* pParams, void* pResult, void* pInfo, unsigned int* pArg) = 0;
    virtual long __stdcall get_Count(long* pCount) = 0;
    virtual long __stdcall Add(IApplication_1412A7680* pApplication) = 0;
};
struct Reference_1412A7680
{
    IApplication_1412A7680* p;

    __forceinline Reference_1412A7680() : p(nullptr) {}
    __forceinline ~Reference_1412A7680() { if (p) p->Release(); }
    __forceinline IApplication_1412A7680* operator->() const { return p; }
};
struct OutStream_141063CE0;
OutStream_141063CE0* sub_0000000141063CE0(OutStream_141063CE0* pStream, unsigned long long nValue);   // 0x0000000141063CE0
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, unsigned long long nValue)
{
    return (sub_00000001402DD770_Stream&)*sub_0000000141063CE0((OutStream_141063CE0*)&tStream, nValue);
}
// What the lambda captured.
struct AddApplication_1412A7680
{
    long& nResult;                          // 0x00
    IApplications_1412A7680*& pApplications;   // 0x08

    long operator()(wchar_t* const& szPath, wchar_t* const& szName) const;
};
// Makes a firewall entry for the program and adds it to the list.
// 0x00000001412A7680
long AddApplication_1412A7680::operator()(wchar_t* const& szPath, wchar_t* const& szName) const
{
    Reference_1412A7680 tApplication;
    nResult = CoCreateInstance(g_000000014170B010, nullptr, 1, g_000000014170B068, (void**)&tApplication.p);
    if (nResult < 0)
    {
        LOG_ERROR_1412A7680 << "Failed get INetFwAuthorizedApplication interface: " << (unsigned long long)(long long)nResult;
        return nResult;
    }
    tApplication->put_ProcessImageFileName(szName);
    tApplication->put_Name(szPath);
    return pApplications->Add(tApplication.p);
}
