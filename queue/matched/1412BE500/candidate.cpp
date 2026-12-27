// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Connection_1412BE500;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCount);

// What the callback carries.
struct Capture_1412BE500
{
    Connection_1412BE500* pConnection;      // 0x00
    long long nTime;                        // 0x08
};
struct Target_1412BE500
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412BE500
{
    unsigned long long aWords[5];           // 0x00

    Callback_1412BE500() {}
    Callback_1412BE500(const Capture_1412BE500& t);
    ~Callback_1412BE500()
    {
        Target_1412BE500* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1412BE500*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1412BE500*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

extern void* g_000000014170C7D8[];   // 0x000000014170C7D8

struct Loop_1412BE500
{
    virtual void Slot0();
    virtual unsigned long long Post(const String_1400357E0& tName, const Callback_1412BE500& tCallback);
};
struct Queue_1412BFAC0
{
    char a[0xA0];

    void Push(const unsigned long long& tValue);   // 0x00000001412BFAC0
};
struct Connection_1412BE500
{
    char unk0x000[0x18];
    Loop_1412BE500* pLoop;                  // 0x018
    char unk0x020[0x10];
    Queue_1412BFAC0 tPosted;                // 0x030
};
inline Callback_1412BE500::Callback_1412BE500(const Capture_1412BE500& t)
{
    aWords[0] = (unsigned long long)g_000000014170C7D8;
    *reinterpret_cast<Capture_1412BE500*>(&aWords[1]) = t;
}
inline long long GetTime()
{
    long long nTime;
    QueryPerformanceCounter(&nTime);
    return nTime;
}
// The socket connected: tells the loop, under the name of the original's method and with the time, and keeps the number that
// the loop gives.
// 0x00000001412BE500
void sub_00000001412BE500(Connection_1412BE500* pConnection)
{
    unsigned long long nValue;
    QueryPerformanceCounter((long long*)&nValue);
    nValue = pConnection->pLoop->Post(String_1400357E0("TcpClientImpl::bsSocketConnected", 0x20), Callback_1412BE500(Capture_1412BE500{ pConnection, (long long)nValue }));
    pConnection->tPosted.Push(nValue);
}
