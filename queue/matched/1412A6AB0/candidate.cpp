// iblis: std:c++17
#include <atomic>
#include <new>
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

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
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
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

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
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_Log();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141DCE268))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_Log() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141DCE1A0), 4, "", 0).Stream()

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_141311330& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
struct OutStream_141063CE0;
OutStream_141063CE0* sub_0000000141063CE0(OutStream_141063CE0* pStream, unsigned long long nValue);   // 0x0000000141063CE0
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, long nValue)
{
    return (sub_00000001402DD770_Stream&)*sub_0000000141063CE0((OutStream_141063CE0*)&tStream, nValue);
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
// The firewall's interfaces (netfw.h), as far as they are used here.
struct INetFwProfile : IDispatch {};
struct INetFwPolicy : IDispatch
{
    virtual long __stdcall get_CurrentProfile(INetFwProfile** ppProfile);
};
struct INetFwMgr : IDispatch
{
    virtual long __stdcall get_LocalPolicy(INetFwPolicy** ppPolicy);
};
extern const Guid g_000000014170B020;   // 0x000000014170B020
extern const Guid g_000000014170B078;   // 0x000000014170B078

// The Windows firewall's settings for the current network.
struct Firewall
{
    bool bReady;                            // 0x00
    ComPtr<INetFwMgr> tManager;             // 0x08
    ComPtr<INetFwPolicy> tPolicy;           // 0x10
    ComPtr<INetFwProfile> tProfile;         // 0x18

    Firewall();
};

// 0x00000001412A6AB0
Firewall::Firewall()
    : bReady(CoInitializeEx(nullptr, 2) >= 0)
{
    if (!bReady)
    {
        LOG_ERROR_Log << "Failed to init com";
        return;
    }
    long nResult = CoCreateInstance(g_000000014170B020, nullptr, 1, g_000000014170B078, (void**)&tManager);
    if (nResult < 0)
    {
        LOG_ERROR_Log << "Failed get INetFwMgr interface: " << nResult;
        tManager.Reset();
        bReady = false;
        CoUninitialize();
        return;
    }
    nResult = tManager->get_LocalPolicy(&tPolicy);
    if (nResult < 0)
    {
        LOG_ERROR_Log << "Failed get INetFwPolicy interface: " << nResult;
        // non-original: a use that leaves no code; it only weighs the value for the register allocator
        if ((int)(long long)this) { for (int nOnce = 1; nOnce; --nOnce) {} }
        tManager.Reset();
        tPolicy.Reset();
        bReady = false;
        CoUninitialize();
        return;
    }
    nResult = tPolicy->get_CurrentProfile(&tProfile);
    if (nResult < 0)
    {
        LOG_ERROR_Log << "Failed get INetFwProfile interface: " << nResult;
        tManager.Reset();
        tPolicy.Reset();
        tProfile.Reset();
        bReady = false;
        CoUninitialize();
        return;
    }
}
