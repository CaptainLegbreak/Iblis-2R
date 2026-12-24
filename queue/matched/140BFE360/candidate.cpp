union LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER* pCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
struct Param2_1400648B0 { unsigned long long value; };
#include <atomic>
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

inline unsigned long long Nanoseconds()
{
    LARGE_INTEGER tCount;
    QueryPerformanceCounter(&tCount);
    const unsigned long long nCount = tCount.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct IRequest_140BFE360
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
struct IListener_140BFE360
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Added0();
    virtual void OnRequest(IRequest_140BFE360* pRequest);
};

struct View { const char* p; unsigned long long n; View(const char* sz) : p(sz), n(*sz ? strlen(sz) : 0) {} };
struct Name_140BFE360 : String_1400357E0 { 
    void Assign(const char* sz) { (&this->assign(sz, { *sz ? strlen(sz) : 0 })); }
    void Set(const View& v) { (&this->assign(v.p, { v.n })); }
    void Put(const char* sz, unsigned long long n) { (&this->assign(sz, { n })); }
    Name_140BFE360& operator=(const char* sz) { (&this->assign(sz, { *sz ? strlen(sz) : 0 })); return *this; }
};
inline void Assign(String_1400357E0& t, const char* sz) { (&(&t)->assign(sz, { *sz ? strlen(sz) : 0 })); }
inline void Assign(String_1400357E0& t, const View& v) { (&(&t)->assign(v.p, { v.n })); }
struct Object_140BFE360
{
    void* p00;
    IListener_140BFE360* pListener;         // 0x08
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
    Name_140BFE360 tName;                 // 0x70

    void OnRequest(IRequest_140BFE360* pRequest);
};

// Notes when a request came and what it says, then passes it on.
// 0x0000000140BFE360
void Object_140BFE360::OnRequest(IRequest_140BFE360* pRequest)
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
