union LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER* pCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
#include <atomic>
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

inline unsigned long long Nanoseconds()
{
    LARGE_INTEGER tCount;
    QueryPerformanceCounter(&tCount);
    const unsigned long long nCount = tCount.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct IRequest_140C798F0
{
    virtual unsigned long long Get0();
    virtual unsigned long long Get1();
    virtual unsigned long long Get2();
    virtual unsigned long long Get3();
    virtual int Get4();
    virtual void Slot5();
    virtual void Slot6();
    virtual const char* GetName();
};
struct IListener_140C798F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void OnRequest(IRequest_140C798F0* pRequest);
};

struct View { const char* p; unsigned long long n; View(const char* sz) : p(sz), n(*sz ? strlen(sz) : 0) {} };
struct Name_140C798F0 : String_140035890 { 
    void Assign(const char* sz) { sub_0000000140069E00(this, sz, { *sz ? strlen(sz) : 0 }); }
    void Set(const View& v) { sub_0000000140069E00(this, v.p, { v.n }); }
    void Put(const char* sz, unsigned long long n) { sub_0000000140069E00(this, sz, { n }); }
    Name_140C798F0& operator=(const char* sz) { sub_0000000140069E00(this, sz, { *sz ? strlen(sz) : 0 }); return *this; }
};
inline void Assign(String_140035890& t, const char* sz) { sub_0000000140069E00(&t, sz, { *sz ? strlen(sz) : 0 }); }
inline void Assign(String_140035890& t, const View& v) { sub_0000000140069E00(&t, v.p, { v.n }); }
struct Object_140C798F0
{
    void* p00;
    IListener_140C798F0* pListener;         // 0x08
    char pad10[8];
    unsigned long long nTime;               // 0x18
    char pad20[8];
    int nState;                             // 0x28
    char pad2C[0xC];
    std::atomic<int> n38;                     // 0x38
    std::atomic<unsigned long long> n40;                 // 0x40
    unsigned long long n48;                 // 0x48
    unsigned long long n50;                 // 0x50
    unsigned long long n58;                 // 0x58
    unsigned long long n60;                 // 0x60
    int n68;                                // 0x68
    Name_140C798F0 tName;                 // 0x70

    void OnRequest(IRequest_140C798F0* pRequest);
};

// Notes when a request came and what it says, then passes it on.
// 0x0000000140C798F0
void Object_140C798F0::OnRequest(IRequest_140C798F0* pRequest)
{
    nTime = Nanoseconds();
    nState = 3;
    n38.store(1, std::memory_order_relaxed);
    n40.store(0, std::memory_order_relaxed);
    tName = pRequest->GetName();
    n48 = pRequest->Get0();
    n50 = pRequest->Get1();
    n58 = pRequest->Get2();
    n60 = pRequest->Get3();
    n68 = pRequest->Get4();
    pListener->OnRequest(pRequest);
}
