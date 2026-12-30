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
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
bool sub_0000000140BA7B60(void* pThis, int nUnused);   // 0x0000000140BA7B60
// iblis: differs its callers pass a second argument, which it never reads

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;                     // 0x00
    unsigned int dwHighDateTime;                    // 0x04
};
union D2LargeIntegerStrc
{
    struct
    {
        unsigned int dwLowPart;
        unsigned int dwHighPart;
    };
    unsigned long long nQuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
inline long long GetSystemTimeNanoseconds()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    D2LargeIntegerStrc tValue;
    tValue.dwHighPart = tTime.dwHighDateTime;
    tValue.dwLowPart = tTime.dwLowDateTime;
    const long long nTicks = tValue.nQuadPart - 116444736000000000ll;
    for (int nOnce = 1; nOnce < 2; ++nOnce) {}   // non-original: keeps the subtraction and the product apart, as the original has them
    return nTicks * 100;
}

struct Target_140BA1A90
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const unsigned long long& nError, const char* const& szMessage, const long long& nTime);
};
// A callable slot: inline, its vtable first, or on the heap behind a pointer whose lowest bit is set; 1 alone is empty.
struct Payload_1412F4B00
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
    };
    char aStorage[0x20];                    // 0x08
};
struct Callback_140BA1A90 : Payload_1412F4B00
{
    Callback_140BA1A90() {}
    Callback_140BA1A90(Callback_140BA1A90&& t) { sub_00000001400660D0(&nValue, &t.nValue); }
    Target_140BA1A90* Get()
    {
        return bHeap ? reinterpret_cast<Target_140BA1A90*>(nValue & ~1ull) : reinterpret_cast<Target_140BA1A90*>(this);
    }
    void operator()(unsigned long long nError, const char* szMessage, long long nTime) { Get()->Invoke(nError, szMessage, nTime); }
    ~Callback_140BA1A90()
    {
        if (Target_140BA1A90* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
// What the caller wants called with the answer, and a word of its own.
struct Lambda_140BA1A90
{
    Callback_140BA1A90 tDone;               // 0x00
    unsigned long long n28;                 // 0x28

    Lambda_140BA1A90(Callback_140BA1A90&& t, unsigned long long n) : tDone(static_cast<Callback_140BA1A90&&>(t)), n28(n) {}
};
struct Client_140BA1A90
{
    void Request(void* pTarget, Lambda_140BA1A90&& tDone);   // 0x0000000140BA1A90
};

extern void* g_00000001417181C0[];   // 0x00000001417181C0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct String_14132D010
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set: inline storage
    char aBuffer[16];                       // 0x18

    String_14132D010()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_14132D010()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Base_14132D010
{
    const void* pVtbl;

    Base_14132D010() {}
    explicit Base_14132D010(const void* p) : pVtbl(p) {}
    ~Base_14132D010() { pVtbl = g_000000014167F0C8; }
};
// The request for the server's time.
struct Object_14132D010 : Base_14132D010
{
    String_14132D010 tName;                 // 0x08
    unsigned long long n30;                 // 0x30

    Object_14132D010() : Base_14132D010((const char*)g_00000001417181C0) { n30 = 0; } 
    ~Object_14132D010() { pVtbl = (const char*)g_00000001417181C0; }
};

struct Leaderboards_140BA66E0
{
    char pad00000[0x2F040];
    long long nClockOffset;                 // 0x2F040: the lowest number while it isn't known
    long long n2F048;                       // 0x2F048
    Client_140BA1A90* pClient;              // 0x2F050

    bool HasTime() const { return nClockOffset != (long long)0x8000000000000000ull; }
    long long Now() const
    {
        if (sub_0000000140BA7B60(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x544FC0, 1) && HasTime())
            return GetSystemTimeNanoseconds() + nClockOffset;
        return 0;
    }
    void sub_0000000140BA18D0(Callback_140BA1A90 tDone);
};

// Calls back with the server's time, at once when this machine's distance from it is known and after asking the server otherwise.
// 0x0000000140BA18D0
void Leaderboards_140BA66E0::sub_0000000140BA18D0(Callback_140BA1A90 tDone)
{
    if (HasTime())
        tDone(0, nullptr, Now());
    else
        pClient->Request(&static_cast<Object_14132D010&>(static_cast<Object_14132D010&&>(Object_14132D010())),
            Lambda_140BA1A90(static_cast<Callback_140BA1A90&&>(tDone), reinterpret_cast<unsigned long long>(this)));
}
