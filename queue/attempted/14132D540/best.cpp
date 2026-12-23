// iblis: std:c++17
#include <atomic>
#include <new>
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
    struct Raw {};
    __forceinline Text_1413A0190(Raw) {}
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

struct sub_0000000140326C60_Buffer
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Unk20() = 0;
    virtual void Unk28() = 0;
    virtual void Unk30() = 0;
    virtual void Unk38() = 0;
    virtual void Unk40() = 0;
    virtual void Unk48() = 0;
    virtual long long Write(const char* pData, long long nCount) = 0;   // 0x50
};

struct sub_0000000140326C60_Base
{
    void* pVtable;                              // 0x00
    sub_0000000140326C60_Buffer* pBuffer;       // 0x08
    int nState;                                 // 0x10
};

struct sub_0000000140326C60_Stream
{
    int* pVbTable;                              // 0x00

    sub_0000000140326C60_Base* Base()
    {
        return reinterpret_cast<sub_0000000140326C60_Base*>(reinterpret_cast<char*>(this) + pVbTable[1]);
    }
};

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
struct OutStream_1410E7FB0;
OutStream_1410E7FB0* sub_00000001410E7FB0(OutStream_1410E7FB0* pStream, unsigned long long nValue);   // 0x00000001410E7FB0
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, long nValue)
{
    return (sub_0000000140326C60_Stream&)*sub_00000001410E7FB0((OutStream_1410E7FB0*)&tStream, nValue);
}
struct Guid
{
    unsigned int nData1;
    unsigned short nData2;
    unsigned short nData3;
    unsigned char aData4[8];
};
extern "C" __declspec(dllimport) long __stdcall CoInitializeEx(void* pReserved, unsigned int nModel);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const Guid& tClass, void* pOuter, unsigned int nContext, const Guid& tInterface, void** ppObject);

struct IUnknown
{
    virtual long __stdcall QueryInterface(const Guid& tId, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct IDispatch : IUnknown
{
    virtual long __stdcall GetTypeInfoCount(unsigned int* pCount);
    virtual long __stdcall GetTypeInfo(unsigned int n, unsigned long nLocale, void** ppInfo);
    virtual long __stdcall GetIDsOfNames(const Guid& tId, wchar_t** ppNames, unsigned int nNames, unsigned long nLocale, long* pIds);
    virtual long __stdcall Invoke(long nMember, const Guid& tId, unsigned long nLocale, unsigned short nFlags, void* pParams, void* pResult, void* pInfo, unsigned int* pError);
};
// Holds one reference to a COM object.
template <class T> struct ComPtr
{
    T* p;

    __forceinline ComPtr() : p(nullptr) {}
    __forceinline ~ComPtr() { Reset(); }
    __forceinline void Reset()
    {
        T* const pOld = p;
        if (pOld)
        {
            p = nullptr;
            pOld->Release();
        }
    }
    __forceinline T* operator->() const { return p; }
    __forceinline T** operator&() { return &p; }
};
#include <wchar.h>
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* hModule, wchar_t* szPath, unsigned long nSize);
extern "C" __declspec(dllimport) int __stdcall PathCanonicalizeW(wchar_t* szTo, const wchar_t* szFrom);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nPage, unsigned long nFlags, const char* pText, int nText, wchar_t* pTo, int nTo);
extern "C" __declspec(dllimport) wchar_t* __stdcall SysAllocString(const wchar_t* sz);
extern "C" __declspec(dllimport) wchar_t* __stdcall SysAllocStringLen(const wchar_t* sz, unsigned int nLength);
extern "C" __declspec(dllimport) void __stdcall SysFreeString(wchar_t* sz);
extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240
#pragma intrinsic(wcslen)
[[noreturn]] void sub_000000014132BCF0(long hr);   // 0x000000014132BCF0

// ATL's string for COM calls, as far as it is used here.
struct CComBSTR
{
    wchar_t* m_str;                         // 0x00

    __forceinline CComBSTR(const wchar_t* pSrc)
    {
        if (pSrc == nullptr)
            m_str = nullptr;
        else
        {
            m_str = SysAllocString(pSrc);
            if (!m_str)
                sub_000000014132BCF0((long)0x8007000E);
        }
    }
    __forceinline CComBSTR(const char* pSrc)
    {
        m_str = A2WBSTR(pSrc);
        if (!m_str && pSrc != nullptr)
            sub_000000014132BCF0((long)0x8007000E);
    }
    __forceinline ~CComBSTR() { SysFreeString(m_str); }
    static __forceinline wchar_t* A2WBSTR(const char* lp)
    {
        const int nLen = MultiByteToWideChar(3, 0, lp, -1, nullptr, 0);
        wchar_t* str = SysAllocStringLen(nullptr, nLen - 1);
        if (str != nullptr)
        {
            const int nResult = MultiByteToWideChar(3, 0, lp, -1, str, nLen);
            if (nResult != nLen)
            {
                SysFreeString(str);
                return nullptr;
            }
        }
        return str;
    }
};

struct IApplications_14132DC30 : IUnknown {};
struct INetFwProfile : IDispatch
{
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual long __stdcall get_AuthorizedApplications(IApplications_14132DC30** ppApplications);
};
// Adds a program to the list of those the firewall lets through.
struct AddApplication_14132DC30
{
    long& nResult;                          // 0x00
    IApplications_14132DC30*& pApplications;   // 0x08

    long operator()(wchar_t* const& szPath, wchar_t* const& szName) const;   // 0x000000014132DC30
};
struct WideText
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x20];                     // 0x18

    WideText(const WideText& other);
    __forceinline ~WideText()
    {
        if (!bNotOwned)
        {
            wchar_t* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct Array_A2CEF0;
// A text handed over to the function that is called with it.
struct WideTemporary
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    wchar_t aBuffer[0x10];                  // 0x18

    __forceinline WideTemporary(const wchar_t* pText, unsigned long long nLength) { sub_0000000140A2CBF0((Array_A2CEF0*)this, pText, nLength); }
    static void sub_0000000140A2CBF0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0
};
WideText sub_000000014132C810(WideTemporary* pPath);   // 0x000000014132C810
WideText sub_000000014132C580();   // 0x000000014132C580
void sub_000000014132C9A0(const wchar_t* szProgram);   // 0x000000014132C9A0
String_140035890* sub_000000014132BBF0(String_140035890* pResult, const unsigned char* pData, unsigned long long nSize);   // 0x000000014132BBF0
int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const void* pValue)
{
    char szValue[0x18];
    const long long nLength = sub_00000001400E7CB0(szValue, (void*)sizeof(szValue), "%p", pValue);
    if (nLength > 0)
    {
        const int nState = tStream.Base()->nState;
        if (!nState)
        {
            if (tStream.Base()->pBuffer->Write(szValue, nLength) != nLength)
                tStream.Base()->nState |= 1;
        }
        else
            tStream.Base()->nState = nState | 1;
    }
    return tStream;
}
struct Firewall_14132DDF0
{
    bool bReady;                            // 0x00
    void* pManager;                         // 0x08
    void* pPolicy;                          // 0x10
    INetFwProfile* pProfile;                // 0x18

    bool IsEnabled();   // 0x000000014132DDF0
    void Allow(const WideText& tProgram);
};
// The text of a wide string for the log.
struct NarrowText : Text_1413A0190
{
    __forceinline NarrowText(const WideText& t) : Text_1413A0190(Text_1413A0190::Raw()) { sub_000000014132BBF0((String_140035890*)this, (const unsigned char*)t.pData, t.nSize); }
};

// Lets the game (or the program of the given path) and the Bonjour service through the firewall; without the rights to do it here, a
// helper program with more rights does.
// 0x000000014132D540
void Firewall_14132DDF0::Allow(const WideText& tProgram)
{
    if (!IsEnabled())
        return;
    ComPtr<IApplications_14132DC30> tApplications;
    long nResult = pProfile->get_AuthorizedApplications(&tApplications);
    if (nResult < 0)
    {
        LOG_ERROR_Log << "Failed get INetFwAuthorizedApplications interface: " << nResult;
        return;
    }
    const AddApplication_14132DC30 Add = { nResult, tApplications.p };
    wchar_t szPath[0x104] = {};
    if (tProgram.nSize == 0)
        GetModuleFileNameW(nullptr, szPath, 0x104);
    else
        wcsncpy(szPath, tProgram.pData, 0x104);
    WideTemporary tTemporary(szPath, *szPath ? wcslen(szPath) : 0);
    const WideText tName = sub_000000014132C810(&tTemporary);
    const WideText tBonjour = sub_000000014132C580();
    wchar_t szProgram[0x104] = {};
    PathCanonicalizeW(szProgram, szPath);
    const CComBSTR tProgramPath(szProgram);
    const CComBSTR tBonjourPath((const wchar_t*)tBonjour.pData);
    nResult = Add(CComBSTR((const wchar_t*)tName.pData).m_str, tProgramPath.m_str);
    if (nResult == (long)0x80070005 || nResult == (long)0x8000FFFF)
        sub_000000014132C9A0(tProgramPath.m_str);
    else if (nResult < 0)
        LOG_ERROR_Log << "Failed add game to windows firewall [" << (const void*)szProgram << "]: " << nResult;
    else
    {
        nResult = Add(CComBSTR("Bonjour Service").m_str, tBonjourPath.m_str);
        if (nResult == (long)0x80070005 || nResult == (long)0x8000FFFF)
            sub_000000014132C9A0(tProgramPath.m_str);
        else if (nResult < 0)
            LOG_ERROR_Log << "Failed add Bonjour to windows firewall [" << NarrowText(tBonjour) << "]: " << nResult;
    }
}
