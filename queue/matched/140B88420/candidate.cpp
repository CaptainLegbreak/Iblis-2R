// iblis: fp:fast
// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength); // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aBuffer[16];             // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }

    String_1400357E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Settings_140BB0CF0
{
    bool sub_0000000140BB0CF0(const String_1400357E0& tKey, void* pValue); // 0x0000000140BB0CF0
};

struct Manager
{
    char _unk0x0[0x50B770];
    Settings_140BB0CF0 tSettings; // 0x50BA20
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

long long sub_0000000140B53740(const char* pText, char** ppEnd, int nBase, void* pLocale); // 0x0000000140B53740

// The ladder request rate limit in nanoseconds: the "ladder_rate_limit_ms" setting (capped at 30 s) when it is set
// to a positive number of milliseconds, otherwise one second.
// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000140B88420
long long sub_0000000140B88420(long long u0_, long long u1_)
{
    struct { long long v; } nLimitHeld;   // non-original: a one-member struct decides the register
    nLimitHeld.v = 1000000000; long long& nLimit = nLimitHeld.v;
    String_1400357E0 tValue;
    if (((Manager*)sub_0000000140B8B7B0())->tSettings.sub_0000000140BB0CF0(String_1400357E0("ladder_rate_limit_ms", 0x14), &tValue))
    {
        char* pEnd;
        long long nMilliseconds = sub_0000000140B53740(tValue.pData, &pEnd, 10, nullptr);
        nMilliseconds = nMilliseconds > 30000 ? 30000 : nMilliseconds;
        if (nMilliseconds > 0)
            nLimit = nMilliseconds * 1000000;
    }
    return nLimit;
}
